#ifndef BASE_GLUTILS_H
#define BASE_GLUTILS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <glad/glad.h>
#include "error.h"

NODISCARD code shaderLoadCompute(GLuint* program, const char* filepath);
NODISCARD code shaderLoadVF(GLuint* program, const char* vertPath, const char* fragPath);

#ifdef __cplusplus
}
#endif

#endif
