#ifndef COMMON_HELPERS_H
#define COMMON_HELPERS_H

#include <string.h>

#define NODISCARD [[nodiscard]]

#define ASSET_PATH "../assets/"
#define IMAGE_PATH ASSET_PATH "images/"
#define SHADER_PATH ASSET_PATH "shaders/"

#define STR(x) #x

#define __FILENAME__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)

#endif
