#ifndef BASE_ERROR_H
#define BASE_ERROR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "helpers.h"
#include "types.h"

typedef int code;

const char* codeName(code err);
code logErr(code err, const char* filename, int line, const char* func, const char* msg, ...);

#ifdef MSG_LOG
#define MSG(err, ...) logErr(err, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__, "")
#else
#define MSG(err, ...) err
#endif

#define IGNORE(expr)     (void)expr

#define RC_OK               0

#define RC_WARN             1
#define RC_WSHRINK          2

#define RC_ERR             -1
#define RC_ENOMEM          -2
#define RC_ESHADER         -3
#define RC_EFILE           -4
#define RC_EOUTOFBOUNDS    -6
#define RC_ERANGE          -7

#ifdef __cplusplus
}
#endif

#endif
