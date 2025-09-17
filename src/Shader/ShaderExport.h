
#ifndef Shader_API_H
#define Shader_API_H

#ifdef SHADER_STATIC_DEFINE
#  define Shader_API
#  define SHADER_NO_EXPORT
#else
#  ifndef Shader_API
#    ifdef Shader_EXPORTS
        /* We are building this library */
#      define Shader_API __declspec(dllexport)
#    else
        /* We are using this library */
#      define Shader_API __declspec(dllimport)
#    endif
#  endif

#  ifndef SHADER_NO_EXPORT
#    define SHADER_NO_EXPORT 
#  endif
#endif

#ifndef SHADER_DEPRECATED
#  define SHADER_DEPRECATED __declspec(deprecated)
#endif

#ifndef SHADER_DEPRECATED_EXPORT
#  define SHADER_DEPRECATED_EXPORT Shader_API SHADER_DEPRECATED
#endif

#ifndef SHADER_DEPRECATED_NO_EXPORT
#  define SHADER_DEPRECATED_NO_EXPORT SHADER_NO_EXPORT SHADER_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef SHADER_NO_DEPRECATED
#    define SHADER_NO_DEPRECATED
#  endif
#endif

#endif /* Shader_API_H */
