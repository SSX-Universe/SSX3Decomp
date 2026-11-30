#ifndef WSCRIPT_WSCRIPTNULLTYPE_H
#define WSCRIPT_WSCRIPTNULLTYPE_H

// The unused last member of a script argument struct (PSP name).
struct WScriptNullType {
};

// A matching device with no known source name (see docs/problematic_functions.md): retail keeps the repeated
// 0.0f defaults of some argument structs in an FP register and stores them with swc1. GCC 2.95 only does that
// when each value comes back from an inline function; a literal is stored with sw $zero.
inline float unknownDefaultFloat(float value) { return value; }

#endif /* WSCRIPT_WSCRIPTNULLTYPE_H */
