/* Freestanding C++ may emit these calls when copying or initializing objects. */
void *memset(void *dst, int value, unsigned size) {
    unsigned char *p = dst;
    for (unsigned i = 0; i < size; ++i) p[i] = (unsigned char)value;
    return dst;
}
void *memcpy(void *dst, const void *src, unsigned size) {
    unsigned char *out = dst;
    const unsigned char *in = src;
    for (unsigned i = 0; i < size; ++i) out[i] = in[i];
    return dst;
}
