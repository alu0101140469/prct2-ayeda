#include "AntInverse.h"
#include "Tape.h"

#include <stdexcept>

AntInverse::AntInverse(std::string const& typeName,
                       unsigned x, unsigned y,
                       Orientation orient,
                       std::string const& ansiColorCode)
    : PatternAnt(typeName, x, y, orient, ansiColorCode),
      m_incColor(true)
{
}

bool AntInverse::step(Tape & tape)
{
    if (!tape.isInside(m_x, m_y)) {
        return false;
    }

    const unsigned n = tape.nColors();
    if (n < 2) {
        throw std::logic_error("AntInverse::step: nColors debe ser >= 2");
    }

    // Leer color actual
    unsigned curColor = tape.getColor(static_cast<unsigned>(m_x), static_cast<unsigned>(m_y));

    // girar patron
    char rule = m_pattern[curColor % m_pattern.size()];
    if (rule == 'D') turnRight();
    else turnLeft();

    // actualiza color
    unsigned nextColor = curColor;

    if (m_incColor) {
        if (curColor + 1u >= n) {
            // decrementa al ser el ultimo
            m_incColor = false;
            nextColor = n - 2u;
        } else {
            nextColor = curColor + 1u;
        }
    } else {
        if (curColor == 0u) {
            // Si está en el primero, vuelve a incrementar
            m_incColor = true;
            nextColor = 1u;
        } else {
            nextColor = curColor - 1u;
        }
    }

    tape.setColor(static_cast<unsigned>(m_x), static_cast<unsigned>(m_y), nextColor);

    // hormiga avanza
    int nx = m_x;
    int ny = m_y;
    switch (m_orient) {
    case LEFT:  nx = m_x - 1; break;
    case RIGHT: nx = m_x + 1; break;
    case UP:    ny = m_y - 1; break;
    case DOWN:  ny = m_y + 1; break;
    }

    if (!tape.isInside(nx, ny)) {
        return false;
    }

    m_x = nx;
    m_y = ny;
    return true;
}