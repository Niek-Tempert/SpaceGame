#include "error.h"
#include "ansi.h"

#include <stdio.h>
#include <stdarg.h>

inline const char* codeName(code err) {
    switch (err) {
        case RC_OK:            return "Ok";
        
        case RC_WARN:          return "Warning";
        case RC_WSHRINK:       return "Shrink failed warning";
        
        case RC_ERR:           return "Error";
        case RC_ENOMEM:        return "Memory error";
        case RC_ESHADER:       return "Shader error";
        case RC_EFILE:         return "File error";
        case RC_EOUTOFBOUNDS:  return "Out of bounds error";
        case RC_ERANGE:        return "Range error";
        default:               return "Unknown error";
    }
}

inline code logErr(code err, const char* filename, int line, const char* func, const char* msg, ...) {
    const char* style = err < 0
        ?       ANSI_SGR(SGR_RED, SGR_BOLD)
        : err ? ANSI_SGR(SGR_YELLOW, SGR_BOLD)
              : ANSI_SGR(SGR_BLUE, SGR_BOLD);
    fprintf(stderr, "%s%s" ANSI_RESET " at %s:%d in %s", style, codeName(err), filename, line, func);
    
    if (msg[0]) {
        fputs(": ", stderr);
        va_list args;
        va_start(args, msg);
        vfprintf(stderr, msg, args);
        va_end(args);
    }
    fputc('\n', stderr);
    return err;
}
