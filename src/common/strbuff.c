#include "strbuff.h"

#include "mem.h"

code strBuffCat(StrBuff* buff, const char* str, size_t strLen) {
    code err = RC_OK;
    size_t newLen = buff->len + strLen;
    if ((err = MALLOC_ARRAY(&buff->str, &buff->cap, newLen)) < 0) return err;
    memcpy(buff->str + buff->len, str, strLen);
    buff->len = newLen;
    return err;
}

code strBuffInsert(StrBuff* buff, const char* str, size_t strLen, size_t idx) {
    if (idx > buff->len) return MSG(RC_EOUTOFBOUNDS);
    code err = RC_OK;
    size_t newLen = buff->len + strLen;
    if ((err = MALLOC_ARRAY(&buff->str, &buff->cap, newLen)) < 0) return err;
    memmove(buff->str + idx + strLen, buff->str + idx, buff->len - idx);
    memcpy(buff->str + idx, str, strLen);
    buff->len = newLen;
    return err;
}

code strBuffReplace(StrBuff* buff, const char* str, size_t strLen, size_t idxStart, size_t idxEnd) {
    if (idxStart > idxEnd) return MSG(RC_ERANGE); 
    if (idxEnd > buff->len) return MSG(RC_EOUTOFBOUNDS);
    code err = RC_OK;
    size_t rangeSize = idxEnd - idxStart;
    size_t newLen = buff->len + strLen - rangeSize;
    if ((err = MALLOC_ARRAY(&buff->str, &buff->cap, newLen)) < 0) return err;
    memmove(buff->str + idxEnd + strLen - rangeSize, buff->str + idxEnd, buff->len - idxEnd);
    memcpy(buff->str + idxStart, str, strLen);
    buff->len = newLen;
    return err;
}

code strBuffCut(StrBuff* buff, size_t idxStart, size_t idxEnd) {
    if (idxStart > idxEnd) return MSG(RC_ERANGE); 
    if (idxEnd > buff->len) return MSG(RC_EOUTOFBOUNDS);
    code err = RC_OK;
    size_t rangeSize = idxEnd - idxStart;
    size_t newLen = buff->len - rangeSize;
    memmove(buff->str + idxStart, buff->str + idxEnd, buff->len - idxEnd);
    buff->len = newLen;
    return err;
}

code strBuffShrink(StrBuff* buff) {
    char* str = (char*)realloc(buff->str, buff->len);
    if (!str) return MSG(RC_WSHRINK);
    buff->str = str;
    buff->cap = buff->len;
    return RC_OK;
}
