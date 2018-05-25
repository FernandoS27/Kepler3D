#pragma once

#ifdef MSVC
    #define KEPLER_INLINE __forceinline
    #define KEPLER_VECCALL __vectorcall
    #define KEPLER_HINT_INLINE inline
#else
    #define KEPLER_INLINE inline
    #define KEPLER_VECCALL
    #define KEPLER_HINT_INLINE inline
#endif
