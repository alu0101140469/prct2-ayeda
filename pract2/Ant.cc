/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file Ant.cc
 * @brief Implementación de la clase Ant, para representar la hormiga en la simulación.
 */

#include "Ant.h"
#include "Tape.h"
#include <stdexcept>
#include <iostream>

/**
 * @brief Construye la hormiga en (x,y) con orientación (orient) y tipo (typeName).
 * @param x coordenada X inicial
 * @param y coordenada Y inicial
 * @param orient orientación inicial (LEFT, RIGHT, UP, DOWN)
 * @param typeName nombre del tipo de hormiga
 */
Ant::Ant(unsigned x, unsigned y, Orientation orient, std::string const& typeName)
    : m_x(static_cast<int>(x)), m_y(static_cast<int>(y)),
      m_orient(orient), m_typeName(typeName)
{
}

/**
 * @brief Obtiene la coordenada X actual de la hormiga.
 */
unsigned Ant::x() const
{
    return static_cast<unsigned>(m_x);
}

/**
 * @brief Obtiene la coordenada Y actual de la hormiga.
 */
unsigned Ant::y() const
{
    return static_cast<unsigned>(m_y);
}

/**
 * @brief Obtiene la orientación actual.
 */
Ant::Orientation Ant::orient() const
{
    return m_orient;
}

/**
 * @brief Obtiene el tipo de la hormiga.
 */
std::string const& Ant::type() const
{
    return m_typeName;
}

/**
 * @brief Representación de la hormiga como carácter según orientación: <, >, ^, v.
 * @return char con el símbolo de la hormiga
 */
char Ant::symbol() const
{
    switch (m_orient) {
    case LEFT:  return '<';
    case RIGHT: return '>';
    case UP:    return '^';
    case DOWN:  return 'v';
    default:    return '?';
    }
}

/**
 * @brief Devuelve la cadena ANSI con el color asignado (por ejemplo "\033[31m").
 *        Por defecto devuelve sin color.
 */
std::string Ant::ansiColor() const
{
    return std::string();
}

/**
 * @brief Gira la hormiga hacia la izquierda.
 */
void Ant::turnLeft()
{
    switch (m_orient) {
    case LEFT:  m_orient = DOWN; break;
    case DOWN:  m_orient = RIGHT; break;
    case RIGHT: m_orient = UP; break;
    case UP:    m_orient = LEFT; break;
    }
}

/**
 * @brief Gira la hormiga hacia la derecha.
 */
void Ant::turnRight()
{
    switch (m_orient) {
    case LEFT:  m_orient = UP; break;
    case UP:    m_orient = RIGHT; break;
    case RIGHT: m_orient = DOWN; break;
    case DOWN:  m_orient = LEFT; break;
    }
}