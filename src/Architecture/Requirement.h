#pragma once

#include "Types/Types.h"

class Requirement {
public:
    static const Requirement None;

    bool operator==(const Requirement& other);

    operator int() const {
        return i;
    }
    operator u32() const {
        return i;
    }

    explicit operator int*() const {
        return nullptr;
    }

    explicit operator bool() const {
        return (i != Requirement::None.i);
    }


protected:
    Requirement() : i(maxI++) {}
    const u32 i;
    static u32 maxI;
};
