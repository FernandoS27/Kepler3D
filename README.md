
# Kepler3D

**Kepler3D is a physics engine focused in accuracy and performance for games.**

Kepler3D; a physics 3d engine ala box2d. Which follows the philosophy ODIP (Our Deal Is Physics) in which we only focus on the realism of our physics engine. This engine assumes only correct physical behavior, warping and tunneling are not allowed. A change in the physics engine state can only occur through the application of a force, following the classical newton model of mechanics. It may in the future consider freezing objects state.

Kepler3D is named as an honor to the physician Johannes Kepler who discovered "Kepler's three laws of planetary motion" and are the basis of the classical gravity model.

## Demos

All demos will be found a different repository as this is the stand-alone library.

## Building

I heavily suggest building the library using CMake 3.6 or higher

## Contributing
Contributions are welcome as far as they follow the next guidelines:
- No shortcut physics. Kepler3D tries to give a physics explanation to all your objects in a virtual world. We believe in minimalism and avoid non-general representations. For these purpose we provide  subsystems (islands) and the ability to freeze antitunneling.
- Bug fixes should be reported under issues with a way to reproduce the bug (a test code or a simple code).
- All pull requests must stand to the coding conventions: (google coding with modified chromiun style).
- Undefined behavior, exception handling and similar mechanisms are not allowed. Please use the language correctly.

### Documentation
- User manual
- Doxygen document with code comments
- Active user forum

## License

Kepler3D has been under development by Fernando A. Sahmkow B. and uses the [zlib license](http://en.wikipedia.org/wiki/Zlib_License).

Kepler3D was inspired heavily by Box2D() developed by Erin Catto. None of Kepler3D's codebase uses the original Box2D codebase. However, I highly recommend Erin's work and I thank him for designing a ODIP physics engine for games.
