#include "glutils.h"

#include <stdio.h>

#include "mem.h"

static char* errFrag = "#version 330\nout vec4 fragment;\nvoid main() {\nfragment = vec4(1.0f, 0.0f, 1.0f, 1.0);\n}\n";
static char* errVert = "#version 330\nuniform mat4 MVP;\nin vec3 vPos;\nvoid main() {\ngl_Position = MVP * vec4(vPos, 1.0);\n}\n";

NODISCARD static code loadFile(char** data, const char* filepath) {
    code err = RC_OK;

    FILE* file = fopen(filepath, "rb");
    if (!file) return MSG(RC_EFILE, "Couldn't find file at %s", filepath);
    
    if (fseek(file, 0, SEEK_END)) { err = MSG(RC_EFILE); goto cleanup; }
    long length = ftell(file);
    if (length < 0)  { err = MSG(RC_EFILE); goto cleanup; }
    if (fseek(file, 0, SEEK_SET)) { err = MSG(RC_EFILE); goto cleanup; }
    
    char* buffer = (char*)malloc(length + 1);
    if (!buffer) { err = MSG(RC_ENOMEM); goto cleanup; }
    
    fread(buffer, 1, length, file);
    buffer[length] = '\0';

    *data = buffer;

cleanup:
    fclose(file);
    
    return err;
}

NODISCARD static code shaderCompile(GLuint* shader, GLenum type, const char* source) {
    code err = RC_OK;

    GLuint id = glCreateShader(type);
    glShaderSource(id, 1, &source, NULL);
    glCompileShader(id);
    
    GLint success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info_log[512];
        glGetShaderInfoLog(id, 512, NULL, info_log);
        glDeleteShader(id);
        err = MSG(RC_ESHADER, "Shader compilation failed:\n%s", info_log);
        goto cleanup;
    }

    *shader = id;

cleanup:
    return err;
}

NODISCARD static code shaderFromSource(GLuint* program, GLenum type, const char* source) {
    code err = RC_OK;

    GLuint id = 0;
    if ((err = shaderCompile(&id, type, source)) < 0) return err;
    
    GLuint newProgram = glCreateProgram();
    glAttachShader(newProgram, id);
    glLinkProgram(newProgram);
    
    GLint success;
    glGetProgramiv(newProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char info_log[512];
        glGetProgramInfoLog(newProgram, 512, NULL, info_log);
        glDeleteProgram(newProgram);
        err = MSG(RC_ESHADER, "Program linking failed:\n%s", info_log);
        goto cleanup;
    }

    *program = newProgram;

cleanup:
    if (err < 0) glDeleteProgram(newProgram);
    glDeleteShader(id);
    return err;
}

NODISCARD static code shaderFromSourceVF(GLuint* program, const char* vertex, const char* fragment) {
    code err = RC_OK;

    GLuint vshader = 0, fshader = 0;
    if ((err = shaderCompile(&vshader, GL_VERTEX_SHADER, vertex)) < 0) return err;
    if ((err = shaderCompile(&fshader, GL_FRAGMENT_SHADER, fragment)) < 0) goto cleanup;
    
    GLuint newProgram = glCreateProgram();
    glAttachShader(newProgram, vshader);
    glAttachShader(newProgram, fshader);
    glLinkProgram(newProgram);

    GLint success;
    glGetProgramiv(newProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char info_log[512];
        glGetProgramInfoLog(newProgram, 512, NULL, info_log);
        glDeleteProgram(newProgram);
        err = MSG(RC_ESHADER, "Program linking failed:\n%s", info_log);
        goto cleanup;
    }

    *program = newProgram;
    
cleanup:
    if (err < 0) glDeleteProgram(newProgram);
    glDeleteShader(vshader);
    glDeleteShader(fshader);
    return err;
}

code shaderLoadCompute(GLuint* program, const char* filepath) {
    code err = RC_OK;

    char* source = NULL;
    if ((err = loadFile(&source, filepath)) < 0) return err;
    
    err = shaderFromSource(program, GL_COMPUTE_SHADER, source);
    
    free(source);
    return err;
}

code shaderLoadVF(GLuint* program, const char* vertPath, const char* fragPath) {
    code err = RC_OK;
    
    char *vertSrc = NULL, *fragSrc = NULL; 
    if ((err = loadFile(&vertSrc, vertPath)) < 0) goto cleanup;
    if ((err = loadFile(&fragSrc, fragPath)) < 0) goto cleanup;
    
    err = shaderFromSourceVF(program, vertSrc, fragSrc);
    
cleanup:
    free(vertSrc);
    free(fragSrc);

    if (err < 0) {
        err = shaderFromSourceVF(program, errVert, errFrag);
    }

    return err;
}
