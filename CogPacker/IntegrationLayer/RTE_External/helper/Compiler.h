/***************************************************************************/
/*  Compiler abstraction                                                   */
/***************************************************************************/
/*                                                                         */
/*  Minimal AUTOSAR-style compiler abstraction used by the CogPacker       */
/*  sources. Only the macros required by the delivery package are exposed. */
/*                                                                         */
/***************************************************************************/

#ifndef COMPILER_H
#define COMPILER_H

#define AUTOMATIC
#define TYPEDEF

#define CONST(type, memclass) const type
#define VAR(type, memclass)   type

#define FUNC(rettype, memclass)                   rettype
#define FUNC_P2VAR(rettype, ptrclass, memclass)   rettype*
#define FUNC_P2CONST(rettype, ptrclass, memclass) const rettype*
#define P2VAR(rettype, ptrclass, memclass)        rettype*
#define P2CONST(rettype, ptrclass, memclass)      const rettype*
#define CONSTP2VAR(rettype, ptrclass, memclass)   rettype* const
#define CONSTP2CONST(rettype, ptrclass, memclass) const rettype* const
#define P2FUNC(rettype, ptrclass, funcname)       rettype(*funcname)

#ifndef INLINE
#define INLINE inline
#endif

#ifndef LOCAL_INLINE
#define LOCAL_INLINE static inline
#endif

#ifndef STATIC
#define STATIC static
#endif

#endif /* COMPILER_H */
