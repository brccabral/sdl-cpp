#ifndef __TYPES_H__
#define __TYPES_H__

// **********************
// ** Standard library **
//***********************
// -

// **********************
// ** SDL header files **
// **********************
#include <SDL.h> // Uint8, Uint16, Uint32

// **********************
// ** Custom lib files **
// **********************
// -

namespace sdl {
  
  using u8 = Uint8;
  using u16 = Uint16;
  using u32 = Uint32;
  using s8 = Sint8;
  using s16 = Sint16;
  using s32 = Sint32;

} // namespace sdl

#endif // __TYPES_H__
