
# Kepler3D

**Kepler3D is a physics engine focused in accuracy and performance for games.**

Kepler3D; a physics 3d engine based on the classical newton model of physics which models the linear and angular kinematics of rigid bodies in space. In contrast to other physical engines, Kepler3D focuses in 2 core aspects: Accuracy and Efficiency. Kepler3D follows the 3 main laws of newton dynamics: "Every object persists in its state of rest or uniform motion in a straight line unless it is compelled to change that state by forces impressed on it" "Force is equal to the change in momentum per change in time. For a constant mass, for equals mass times acceleration." "For every action there's an equal and opposite re-action."


Kepler3D follows the philosophy ODIP (Our Deal Is Physics) in which we only focus on the realism of our physics engine. This engine assumes only correct physical behavior, damping, warping and tunneling are not allowed. A change in the physics engine state can only occur through the application of a force, following the classical newton model of mechanics.

How does Kepler3D differ from other libraries?


Kepler3D is named as an honor to the physician Johannes Kepler who discovered "Kepler's three laws of planetary motion" and are the basis of the classical gravity model.

## Objectives
- Develop an engine which represents a realistic behavior of rigid bodies in space.
- Model such engine to follow the laws of classical mechanics.
- Model both linear and angular kinematics.
- Provide an advanced collision system made up of basic 3d geometry shapes.
- Provide advanced spatial search algorithms to speed up collision detection.
- Optimize the engine to run in parallel in multiple CPU cores.

## Demos

All demos will be found a different repository as this is the stand-alone library.

## Building

I heavily suggest building the library using CMake 3.6 or higher

## Contributing
Contributions are welcome as far as they follow the next guidelines:
- No shortcut physics. Kepler3D tries to give a physics explanation to all your objects in a virtual world. We believe in minimalism and avoid non-general representations. For this purpose we provide  subsystems (islands) and the ability to freeze antitunneling.
- Bug fixes should be reported under issues with a way to reproduce the bug (a test code or a simple walkthrough).
- All pull requests must stand to the coding conventions: (google coding with modified chromiun style).
- Undefined behavior, exception handling and similar mechanisms are not allowed. Please use the language correctly.

### Documentation
- User manual.
- Doxygen document with code comments.
- Active user forum.

## License

Kepler3D has been under development by Fernando A. Sahmkow B. and uses the [zlib license](http://en.wikipedia.org/wiki/Zlib_License).

Kepler3D was inspired heavily by Box2D() developed by Erin Catto. None of Kepler3D's codebase uses the original Box2D codebase. However, I highly recommend Erin's work and I thank him for designing a ODIP physics engine for games.
