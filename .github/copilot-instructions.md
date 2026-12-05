# C++ Firmware Code Style


## File organization

- [project root] is where the platform.ini file is located.
- Use `.hpp` for headers and `.cpp` for implementations.
- Place declarations under `[project root]/include/<module>/` and
  implementations under the matching
  `[project root]/src/<module>/` directory.
- Name header and implementation files after the primary class, using
  lowercase snake_case. For example, `BoardDigitalInput` belongs in
  `board_digital_input.hpp` and `board_digital_input.cpp`.
- Use `#pragma once` for new headers unless extending a file that already uses
  include guards.
- Put platform/library headers before project headers.
- Use project-relative, module-qualified includes, for example
  `#include "physical_io/board_digital_input.hpp"`.
- Do not use `using namespace` directives.

Every firmware source/header should begin with the existing copyright header:

```cpp
// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>
```

## Namespaces and types

- Put firmware types in a module-specific namespace below
  `cotsbotics`, for example `cotsbotics::mower_controller`,
  `cotsbotics::radio_control`, or `cotsbotics::coordinator`.
- Use PascalCase for classes and structs, such as `RadioController`,
  `MowerControlState`, and `FaultManager`.
- Prefer snake_case for functions, methods, parameters, local variables, and
  state members, as in `read_channel`, `debounce_ticks`, and `fault_code`.
- Existing lifecycle methods use `setup()` for initialization and `tick()` for
  periodic work. Preserve that interface pattern for Arduino-managed components.
- Prefix class data members with `_` in new code, following the dominant style
  in the I/O, radio, and coordinator modules. Preserve `m_` members when
  modifying existing classes that already use that convention.
- Use PascalCase scoped enum types. Name enumerators according to the enum's
  surrounding convention (for example `ControlMode::Manual`,
  `MowerSwitch::OPEN`, or `RadioSwitch::RS_LOW`); do not rename existing
  enumerators merely to normalize them.
- Use uppercase snake_case for compile-time constants:
  `MAX_CHANNEL`, `INPUT_SAMPLE_RATE_MS`, and `MIN_OUTPUT`.
- Prefix interfaces with `I` and name the abstraction as a port or role, for
  example `IDigitalInputPort`.

## Declarations and class layout

- Use `public:` then `private:` class sections.
- Put one declaration per line.
- Mark single-argument constructors `explicit`.
- Mark virtual base destructors with `virtual ... = default` or the
  corresponding `override` implementation as required by the existing class.
- Use `virtual ... override` on implementations declared by an interface.
- Mark read-only queries `const`; additionally use `noexcept` where it is
  guaranteed by the operation.
- Use brace initialization for member defaults, especially state objects and
  counters.
- Initialize reference and owned members in the constructor initializer list.
- Group nested configuration helper classes with their owning class.
- Document public behavior and non-obvious fields with `/// @brief` Doxygen
  comments. Include `@param` and `@return` for non-trivial methods.

## Formatting

- Indent with four spaces; do not use tabs.
- Use Allman braces: place `{` and `}` on separate lines.
- Keep namespace opening and closing braces at column zero/namespace indentation
  and identify the closing namespace with a short comment, such as
  `} // namespace cotsbotics::radio_control`.
- Put binary and boolean operators between spaces.
- Keep comparisons, casts, and reference parameters readable; prefer
  `static_cast<T>(value)` over C-style casts.
- For long constructor definitions or initializer lists, put each parameter or
  initializer on its own line and align continuation indentation.
- Use braces for `if`, `else`, loop, and `switch` bodies even when the body is
  short.
- Place `case` labels inside the `switch` and indent each case body.
- Keep comments concise and explain intent or hardware behavior rather than
  repeating the statement.

## Embedded firmware practices

- Prefer fixed-width integer types from `<stdint.h>` for wire, register, pin,
  and protocol values when size matters.
- Prefer `enum class` and `constexpr` constants over macros and untyped numeric
  literals.
- Avoid dynamic allocation and unnecessary STL facilities in embedded paths.
- Reuse the existing ETL containers where the firmware already requires a
  container.
- Keep interrupt handlers minimal and use `tick()` for deferred processing when
  a periodic main-loop update is required.
- Preserve Arduino naming compatibility for framework entry points and pin
  APIs (`setup`, `loop`, `pinMode`, `digitalRead`, `digitalWrite`).

## Unit tests

- Add native GoogleTest/GoogleMock coverage for every public interface and
  public class method introduced or behaviorally changed.
- Treat the testable public surface as each method declared in a header's
  `public:` section, plus observable state transitions caused through that
  surface.
- Test behavior through public APIs. Do not expose private members, add
  test-only accessors, or make methods virtual solely to test implementation
  details.
- Use mocks or fakes for ports and hardware-facing dependencies, including
  Arduino pins, ADC/DAC devices, radio receivers, and timing services. Native
  tests must not require connected hardware or a running MCU.
- Name test source files `test_<module_or_class>.cpp` in lowercase snake_case.
  Use the first `TEST`/`TEST_F` argument as the component name and the second as
  the observable behavior being verified.
- Add focused cases for normal behavior, defaults, boundaries, invalid input,
  state transitions, and failure or fault handling when those cases are part of
  the public contract. Include at least one case for each distinct branch that
  materially affects the result.
- For lifecycle components, verify `setup()` initializes dependencies and state,
  and verify each relevant `tick()` transition with explicit mock expectations
  or state assertions.
- Use GoogleMock `EXPECT_CALL` assertions for required interactions with
  injected interfaces. Assert output values and resulting state with
  `EXPECT_*`, not by duplicating the implementation or inspecting private data.
- Prefer small, independent tests with descriptive `Arrange`, `Act`, and
  `Assert` structure. Reset shared state between tests through fixtures, local
  objects, or setup methods.
- Keep mock classes under `test/mock/`, name them in snake_case, and update the
  mock whenever the corresponding public interface changes.
- When a public method delegates to another injectable interface, verify the
  required call count, arguments, ordering when behavior depends on ordering,
  and any value returned or propagated by the dependency.
- Cover conversion and edge logic at its minimum, neutral/default, maximum, and
  adjacent or just-outside boundary values when applicable. Avoid floating-point
  equality; use an appropriate tolerance matcher for non-exact values.
- Run native tests with `platformio test -e native` and ensure they pass before
  considering a firmware interface change complete. Hardware-only files may be
  validated by the target firmware build, but their public behavior should still
  be tested natively through a port abstraction whenever possible.
