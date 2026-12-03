#ifndef COMPILER_H
#define COMPILER_H

#define COMPILER_H_AR_RELEASE_MAJOR_VERSION     4U
#define COMPILER_H_AR_RELEASE_MINOR_VERSION     3U
#define COMPILER_H_AR_RELEASE_REVISITON_VERSION 1U

#if defined (__GNUC__) || defined (__clang__)
#define COMPILER_INLINE     inline
#define COMPILER_WEAK       __attribute__((weak))
#else
#error "Compiler.h unsupported compiler"
#endif


#define FUNC(rettype, memclass)                     rettype
#define FUNC_P2CONST(rettype, ptrclass, memclass)   const rettype*
#define FUNC_P2VAR(rettype, ptrclass, memclass)     rettype*

#define P2VAR(ptrtype, memclass, ptrclass)          ptrtype*
#define P2CONST(ptrtype, memclass, ptrclass)        const ptrtype*
#define CONSTP2VAR(ptrtype, memclass, ptrclass)     ptrtype* const
#define CONSTP2CONST(ptrtype, memclass, ptrclass)   const ptrtype* const
#define P2FUNC(rettype, ptrclass, fctname)          rettype (*fctname)
#define CONSTP2FUNC(rettype, ptrclass, fctname)     rettype (* const fctname)

#define VAR(vartype, memclass)                      vartype
#define CONST(consttype, memclass)                  const consttype

#define INLINE                                      COMPILER_INLINE
#define LOCAL_INLINE                                static COMPILER_INLINE
#define STATIC                                      static
#define AUTOMATIC

#endif // COMPILER_H