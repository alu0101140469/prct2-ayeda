/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file PatternAnt.cc
 * @brief Implementación de PatternAnt definida por una cadena de D/I.
 */

#include "PatternAnt.h"
#include "Tape.h"
#include "colors.h"

#include <stdexcept>

/**
 * @brief Construye la hormiga patrón.
 * @param typeName cadena de D/I que define el comportamiento por color (por ejemplo "DI", "DDII")
 * @param x coordenada X inicial
 * @param y coordenada Y inicial
 * @param orient orientación inicial
 * @param ansiColorCode cadena con prefijo ANSI para color en pantalla (por ejemplo "\033[31m")
*/
PatternAnt::PatternAnt(std::string const& typeName,
                       unsigned x, unsigned y,
                       Orientation orient,
                       std::string const& ansiColorCode)
    : Ant(x, y, orient, typeName), m_pattern(typeName), m_ansiColor(ansiColorCode)
{
    if (m_pattern.empty()) {
        // El patrón no puede ser vacío, ya que no habría reglas para ningún color
        throw std::invalid_argument("PatternAnt: el patrón no puede ser vacío");
    }
    // Comprobación de que pattern solo debe contener D o I
    for (char ch : m_pattern) {
        if (ch != 'D' && ch != 'I') {
            throw std::invalid_argument("PatternAnt: el patrón solo puede contener 'D' o 'I'");
        }
    }
}

/**
 * @brief Implementación del movimiento específico.
 *        - lee color actual
 *        - gira según pattern[color % pattern.size()]
 *        - actualiza color (por defecto cycleColor)
 *        - avanza (si puede)
 * @param tape referencia a la cinta donde está la hormiga
 */
bool PatternAnt::step(Tape & tape)
{
    // Verificar posición actual
    if (!tape.isInside(m_x, m_y)) {
        return false;
    }

    // Leer color actual
    unsigned curColor = tape.getColor(static_cast<unsigned>(m_x), static_cast<unsigned>(m_y));

    // Determinar giro en función del patrón
    char rule = m_pattern[curColor % m_pattern.size()];
    if (rule == 'D') { // Girar a la derecha
        turnRight();
    } else { // Girar a la izquierda
        turnLeft();
    }

    // Cambiar color de la celda, y por defecto ciclo +1
    tape.cycleColor(static_cast<unsigned>(m_x), static_cast<unsigned>(m_y));

    // Calcular nueva posición
    int nx = m_x;
    int ny = m_y;
    // Avanzar en la dirección actual
    switch (m_orient) {
    case LEFT:  nx = m_x - 1; break;
    case RIGHT: nx = m_x + 1; break;
    case UP:    ny = m_y - 1; break;
    case DOWN:  ny = m_y + 1; break;
    }

    // Si la nueva posición está fuera, la hormiga no se mueve y devuelve false
    if (!tape.isInside(nx, ny)) {
        return false;
    }

    // Mover a la nueva posición
    m_x = nx;
    m_y = ny;
    return true;
}

/**
 * @brief Devuelve el color ANSI asignado para visualización.
 */
std::string PatternAnt::ansiColor() const
{
    return m_ansiColor;
}