#include "utils.h"
#include "setting_contants.h"

#include <godot_cpp/classes/random_number_generator.hpp>
#include <godot_cpp/classes/texture2d_array.hpp>
#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/dir_access.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/placeholder_texture2d_array.hpp>
#include <godot_cpp/classes/noise_texture2d.hpp>

using namespace godot;

float Utils::InfinityValue = std::numeric_limits<float>::infinity();

float Utils::getNextFloatWithSeed(int seed, float minValue, float maxValue) {
    Ref<RandomNumberGenerator> randomGenerator = memnew(RandomNumberGenerator);
    randomGenerator->set_seed(seed);

    return randomGenerator->randf_range(minValue, maxValue);
}

int Utils::getNextIntWithSeed(int seed, int minValue, int maxValue) {
    Ref<RandomNumberGenerator> randomGenerator = memnew(RandomNumberGenerator);
    randomGenerator->set_seed(seed);

    return randomGenerator->randi_range(minValue, maxValue);
}

String Utils::pathCombineForwardSlash(String directory, String path) {
    if (!directory.ends_with("/")) {
        directory += "/";
    }

    if (path.begins_with("/")) {
        path = path.substr(0, 1);
    }

    directory += path;

    return directory;
}

Ref<Texture2DArray> Utils::texturesToTextureArray(TypedArray<Ref<Texture2D>> textures) {
    TypedArray<Ref<Image>> textureImageArray = TypedArray<Ref<Image>>();

    int width = 0;
    int height = 0;

    Ref<Texture2DArray> textureArray = memnew(Texture2DArray);

    if (!textures.is_empty()) {
        Ref<Texture2D> firstTexture = Ref<Texture2D>(textures[0]);
        if (firstTexture.is_null()) {
            return nullptr;
        }

        Image::Format expectedFormat = Image::Format::FORMAT_RGBA8;
        bool expectedMipmaps = true;
        int expectedWidth = 512;
        int expectedHeight = 512;

        Ref<Image> firstImage = firstTexture->get_image();
        if (firstImage.is_null()) {
            Ref<NoiseTexture2D> firstNoiseTexture = Object::cast_to<NoiseTexture2D>(*firstTexture);
            // If the first texture is a noise, we're gonna let it slip because the image might not be ready yet
            if (firstNoiseTexture.is_null()) {
                return nullptr;
            }

            expectedFormat = firstNoiseTexture->is_normal_map() || !firstNoiseTexture->get_color_ramp().is_null() ? Image::Format::FORMAT_RGBA8 :  Image::Format::FORMAT_L8;
            expectedMipmaps = firstNoiseTexture->is_generating_mipmaps();
            expectedWidth = firstNoiseTexture->get_width();
            expectedHeight = firstNoiseTexture->get_height();
        }

        if (!firstImage.is_null()) {
            expectedFormat = firstImage->get_format();
            expectedMipmaps = firstImage->has_mipmaps();
            expectedWidth = firstImage->get_width();
            expectedHeight = firstImage->get_height();
        }

        for (Ref<Texture2D> texture : textures) {
            if (!texture.is_null()) {
                Ref<Image> textureImage = texture->get_image();
                if (textureImage.is_null()) {
                    Ref<NoiseTexture2D> noiseTexture = Object::cast_to<NoiseTexture2D>(*texture);
                    if (!noiseTexture.is_null()) {
                        UtilsAsyncTextureLoader *asyncTextureLoader = memnew(UtilsAsyncTextureLoader);
                        asyncTextureLoader->setData(textureArray, textureImageArray.size(), texture);
                        textureImageArray.append(Image::create_empty(expectedWidth, expectedHeight, expectedMipmaps, expectedFormat));

                        noiseTexture->connect("changed", Callable(asyncTextureLoader, "onTextureUpdated"));
                    }
                } else {
                    ERR_FAIL_COND_V_MSG(textureImage->get_format() != expectedFormat, nullptr, "The image '" + texture->get_path() + "' does not have the expected format : '" + String::num_int64(expectedFormat) + "'. Actual format : '" + String::num_int64(textureImage->get_format()) + "'");
                    ERR_FAIL_COND_V_MSG(textureImage->has_mipmaps() != expectedMipmaps, nullptr, "The image '" + texture->get_path() + "' does not have the expected mipmaps : '" + expectedMipmaps + "'. Actual mipmaps : '" + textureImage->has_mipmaps() + "'");
                    ERR_FAIL_COND_V_MSG(textureImage->get_width() != expectedWidth, nullptr, "The image '" + texture->get_path() + "' does not have the expected width : '" + String::num_int64(expectedWidth) + "'. Actual width : '" + String::num_int64(textureImage->get_width()) + "'");
                    ERR_FAIL_COND_V_MSG(textureImage->get_height() != expectedHeight, nullptr, "The image '" + texture->get_path() + "' does not have the expected height : '" + String::num_int64(expectedHeight) + "'. Actual height : '" + String::num_int64(textureImage->get_height()) + "'");

                    if (width == 0) {
                        width = textureImage->get_width();
                        height = textureImage->get_height();
                    } else if (textureImage->get_width() != width || textureImage->get_height() != height) {
                        textureImage->resize(width, height);
                    }

                    textureImageArray.append(textureImage);
                }
            }
        }
    }

    if (textureImageArray.size() == 0) {
        return nullptr;
    }

    textureArray->create_from_images(textureImageArray);

    return textureArray;
}

Ref<ShaderMaterial> Utils::createCustomShaderCopy(Ref<ShaderMaterial> customShader, const TypedArray<StringName> transparentSampler2DArrayParams) {
    Ref<ShaderMaterial> newShader = memnew(ShaderMaterial);
    newShader->set_shader(customShader->get_shader());

    for (Dictionary uniform : customShader->get_shader()->get_shader_uniform_list()) {
        String uniformName = uniform["name"];
        newShader->set_shader_parameter((StringName)uniformName, customShader->get_shader_parameter((StringName)uniformName));
    }

    // TODO : Remove that when Godot issue is fixed : https://github.com/godotengine/godot/issues/120417
    // There is an issue with the Shaders in Godot, when having both sampler2DArray and hint_default_transparent (does not seem to happen with default black)
    // Godot produces that error : Uniforms were never supplied for set (3) at the time of drawing, which are required by the pipeline.
    if (transparentSampler2DArrayParams.size() > 0) {
        Ref<PlaceholderTexture2DArray> placeHolderTexture = memnew(PlaceholderTexture2DArray);
        for (StringName transparentSampler2DArrayParam : transparentSampler2DArrayParams) {
            // We need to set it to both shader so godot does not complain about the existing shader
            customShader->set_shader_parameter(transparentSampler2DArrayParam, placeHolderTexture);
            newShader->set_shader_parameter(transparentSampler2DArrayParam, placeHolderTexture);
        }
    }

    if (!customShader->get_next_pass().is_null()) {
        newShader->set_next_pass(customShader->get_next_pass());
    }

    return newShader;
}

bool Utils::isPowerOfTwo(int x) {
    return (x != 0) && ((x & (x - 1)) == 0);
}

Color Utils::getPixelLinear(Ref<Image> image, float x, float y) {
    // Align to pixel centers (GPU-equivalent)
    x -= 0.5f;
    y -= 0.5f;

    int x0 = Math::max(0, (int)Math::floor(x));
    int x1 = Math::min(x0 + 1, image->get_width() - 1);
    int y0 = Math::max(0, (int) Math::floor(y));
    int y1 = Math::min(y0 + 1, image->get_height() - 1);

    float uRatio = x - x0;
    float vRatio = y - y0;
    float uOpposite = 1 - uRatio;
    float vOpposite = 1 - vRatio;

    Color result =
        image->get_pixel(x0, y0) * uOpposite * vOpposite +
        image->get_pixel(x1, y0) * uRatio * vOpposite +
        image->get_pixel(x0, y1) * uOpposite * vRatio +
        image->get_pixel(x1, y1) * uRatio * vRatio;

    return result;
}

float Utils::roundToDecimalPlace(float value, int decimalPlace) {
    const double multiplier = std::pow(10.0, decimalPlace);
    return std::ceil(value * multiplier) / multiplier;
}

Ref<Image> Utils::getBrushImageForIndex(const int targetIndex) {
    TypedArray<Ref<DirAccess>> directories = TypedArray<Ref<DirAccess>>();
    directories.append(DirAccess::open("res://addons/terrabrush/Assets/Brushes/"));

    String customBrushesDirectory = ProjectSettings::get_singleton()->get_setting(SettingContants::CustomBrushesFolder(), SettingContants::CustomBrushesFolderDefaultValue());
    if (!customBrushesDirectory.is_empty() && DirAccess::dir_exists_absolute(customBrushesDirectory)) {
        directories.append(DirAccess::open(customBrushesDirectory));
    }

    int index = 0;
    for (int directoryIndex = 0; directoryIndex < directories.size(); directoryIndex++) {
        Ref<DirAccess> directory = directories[directoryIndex];

        PackedStringArray files = directory->get_files();
        for (int fileIndex = 0; fileIndex < files.size(); fileIndex++) {
            String file = files[fileIndex];

            // Images are not listed on exported games, only the .import files.
            // The .import file name will be used to find the .png files.
            if (!Engine::get_singleton()->is_editor_hint()) {
                file = file.replace(".import", "");
            }

            if (file.ends_with(".png") || file.ends_with(".PNG")) {
                if (index == targetIndex) {
                    Ref<Texture2D> brushImage = ResourceLoader::get_singleton()->load(directory->get_current_dir() + "/" + file);
                    if (brushImage.is_null()) {
                        return nullptr;
                    }

                    return brushImage->get_image();
                }

                index++;
            }
        }
    }

    return nullptr;
}

float Utils::degreeAngleToSlopeFactor(const float value) {
    return 1.0 - Math::cos(Math::deg_to_rad(value));
}

float Utils::slopeFactorToDegreeAngle(const float value) {
    return Math::rad_to_deg(Math::acos(1.0 - value));
}

TypedArray<float> Utils::calculateTangents(TypedArray<Vector3> &vertices, TypedArray<Vector2> &uvs) {
    TypedArray<float> tangents = TypedArray<float>();
    int triangleCount = vertices.size() / 3;

    for (int i = 0; i < triangleCount; i++) {
        Vector3 v0 = vertices[i * 3];
        Vector3 v1 = vertices[i * 3 + 1];
        Vector3 v2 = vertices[i * 3 + 2];

        Vector2 uv0 = uvs[i * 3];
        Vector2 uv1 = uvs[i * 3 + 1];
        Vector2 uv2 = uvs[i * 3 + 2];

        // Calculate the edges
        auto edge1 = v1 - v0;
        auto edge2 = v2 - v0;

        // Calculate the UV space edges
        auto deltaUV1 = uv1 - uv0;
        auto deltaUV2 = uv2 - uv0;

        // Calculate tangent
        auto inversedDeterminant = 1.0f / ((deltaUV1.x * deltaUV2.y) - (deltaUV1.y * deltaUV2.x));
        auto tangent = ((edge1 * deltaUV2.y) - (edge2 * deltaUV1.y)) * inversedDeterminant;
        tangent = tangent.normalized();

        // Create tangent for each vertex of the triangle
        tangents.append(tangent.x);
        tangents.append(tangent.y);
        tangents.append(tangent.z);
        tangents.append(1.0f); // W is for a positive sign (1.0)

        tangents.append(tangent.x);
        tangents.append(tangent.y);
        tangents.append(tangent.z);
        tangents.append(1.0f);

        tangents.append(tangent.x);
        tangents.append(tangent.y);
        tangents.append(tangent.z);
        tangents.append(1.0f);
    }

    return tangents;
}

///////////////
/// Utils object to handle static events
///////////////

void UtilsAsyncTextureLoader::_bind_methods() {
    ClassDB::bind_method(D_METHOD("onTextureUpdated"), &UtilsAsyncTextureLoader::onTextureUpdated);
}

UtilsAsyncTextureLoader::UtilsAsyncTextureLoader() {}

UtilsAsyncTextureLoader::~UtilsAsyncTextureLoader() {}

void UtilsAsyncTextureLoader::setData(Ref<Texture2DArray> &texture2DArray, int textureIndex, Ref<Texture2D> &texture) {
    _texture2DArray = texture2DArray;
    _textureIndex = textureIndex;
    _texture = texture;
}

void UtilsAsyncTextureLoader::onTextureUpdated() {
    _texture2DArray->update_layer(_texture->get_image(), _textureIndex);
    memdelete(this);
}
