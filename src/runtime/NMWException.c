#include <types.h>

typedef void (*ConstructorDestructor)(void*, int);

#define CTORCALL_COMPLETE(ctor, objptr) (((void (*)(void*, int))ctor)(objptr, 1))
#define DTORCALL_COMPLETE(dtor, objptr) (((void (*)(void*, int))dtor)(objptr, -1))

#define ARRAY_HEADER_SIZE 16

class __partial_array_destructor {
private:
    void* p;
    size_t size;
    size_t n;
    ConstructorDestructor dtor;

public:
    size_t i;

    __partial_array_destructor(void* array, size_t elementsize, size_t nelements,
                               ConstructorDestructor destructor);
    ~__partial_array_destructor();
};

__partial_array_destructor::__partial_array_destructor(void* array, size_t elementsize,
                                                       size_t nelements,
                                                       ConstructorDestructor destructor) {
    p = array;
    size = elementsize;
    n = nelements;
    dtor = destructor;
    i = 0;
}

__partial_array_destructor::~__partial_array_destructor() {
    char* ptr;

    if (i < n && dtor) {
        for (ptr = (char*)p + size * i; i > 0; i--) {
            ptr -= size;
            DTORCALL_COMPLETE(dtor, ptr);
        }
    }
}

extern "C" void* __construct_new_array(void* block, ConstructorDestructor ctor,
                                      ConstructorDestructor dtor, size_t size, size_t n) {
    char* ptr;

    if ((ptr = (char*)block) != 0L) {
        size_t* p = (size_t*)ptr;

        p[0] = size;
        p[1] = n;
        ptr += ARRAY_HEADER_SIZE;

        if (ctor) {
            __partial_array_destructor pad(ptr, size, n, dtor);
            char* q;

            for (pad.i = 0, q = (char*)ptr; pad.i < n; pad.i++, q += size) {
                CTORCALL_COMPLETE(ctor, q);
            }
        }
    }
    return ptr;
}

extern "C" void __construct_array(void* ptr, ConstructorDestructor ctor,
                                  ConstructorDestructor dtor, size_t size, size_t n) {
    __partial_array_destructor pad(ptr, size, n, dtor);
    char* p;

    for (pad.i = 0, p = (char*)ptr; pad.i < n; pad.i++, p += size) {
        CTORCALL_COMPLETE(ctor, p);
    }
}

extern "C" void __destroy_arr(void* block, ConstructorDestructor dtor, size_t size,
                              size_t n) {
    char* p;

    for (p = (char*)block + size * n; n > 0; n--) {
        p -= size;
        DTORCALL_COMPLETE(dtor, p);
    }
}
