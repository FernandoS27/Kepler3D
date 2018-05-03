#pragma once

class Requirement
{
public:
  static const Requirement None;

  bool operator== (const Requirement & other);

  operator  int () const { return i; }

  explicit operator int*() const { return nullptr; }

protected:
  Requirement ():i (maxI++)
  {
  }
  const int i;
  static int maxI;
};

const Requirement Requirement::None;
