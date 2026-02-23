#ifndef ANTINVERSE_H
#define ANTINVERSE_H

#include "PatternAnt.h"

class AntInverse : public PatternAnt {
public:
    AntInverse(std::string const& typeName,
               unsigned x, unsigned y,
               Orientation orient,
               std::string const& ansiColorCode = "");

    bool step(Tape & tape) override;

private:
    bool m_incColor;
};

#endif