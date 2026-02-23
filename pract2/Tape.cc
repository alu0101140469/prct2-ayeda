/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file Tape.cc
 * @brief Implementación de la clase Tape (cinta bidimensional)
 */

#include "Tape.h"

#include <iostream>
#include <stdexcept>
#include <iomanip>

/**
* @brief Construye una cinta sizeX x sizeY, inicialmente todas en color 0.
* @param sizeX número de filas (alto)
* @param sizeY número de columnas (ancho)
* @param nColors número de colores (0..nColors-1)
*/
Tape::Tape(unsigned sizeX, unsigned sizeY, unsigned nColors)
    : m_sizeX(sizeX), m_sizeY(sizeY), m_ncolors(nColors),
      m_grid(sizeX, std::vector<unsigned>(sizeY, 0u))
{
    if (sizeX == 0 || sizeY == 0) {
        // Lanzar excepción si el tamaño es inválido
        throw std::invalid_argument("El tamaño de la cinta debe ser mayor que 0");
    }
    if (nColors < 2) {
        // Lanzar excepción si el número de colores es inválido
        throw std::invalid_argument("El número de colores debe ser al menos 2");
    }
}

/**
* @brief Indica si un par de coordenadas está dentro de la cinta.
* @param x coordenada X
* @param y coordenada Y
* @return true si está dentro
*/
bool Tape::isInside(int x, int y) const
{
    return x >= 0 && y >= 0 &&
           static_cast<unsigned>(x) < m_sizeX &&
           static_cast<unsigned>(y) < m_sizeY;
}

/**
* @brief Obtiene el color de la celda (x,y).
* @param x coordenada X
* @param y coordenada Y
* @return color de la celda
*/
unsigned Tape::getColor(unsigned x, unsigned y) const
{
    if (x >= m_sizeX || y >= m_sizeY) {
        throw std::out_of_range("Tape::getColor fuera de rango");
    }
    return m_grid[x][y];
}

/**
* @brief Asigna el color de la celda (x,y).
* @param x coordenada X
* @param y coordenada Y
* @param color nuevo color
* @return el nuevo color
*/
void Tape::setColor(unsigned x, unsigned y, unsigned color)
{
    if (x >= m_sizeX || y >= m_sizeY) {
        // Lanzar excepción si las coordenadas están fuera de rango
        throw std::out_of_range("Tape::setColor fuera de rango");
    }
    if (color >= m_ncolors) {
        // Lanzar excepción si el color es inválido
        throw std::invalid_argument("Tape::setColor: color fuera de rango");
    }
    m_grid[x][y] = color; // Actualiza el color de la celda
}

/**
* @brief Incrementa el color de la celda (x,y) según comportamiento ciclico por defecto.
*        Implementación por defecto: (color+1) % nColors.
* @param x coordenada X
* @param y coordenada Y
* @return el nuevo color
*/
unsigned Tape::cycleColor(unsigned x, unsigned y)
{
    unsigned cur = getColor(x, y);
    unsigned nxt = (cur + 1u) % m_ncolors;
    setColor(x, y, nxt);
    return nxt;
}

/**
* @brief Devuelve el número de colores de la cinta.
* @return número de colores
*/
unsigned Tape::nColors() const
{
    return m_ncolors;
}

/**
* @brief Obtiene el ancho (sizeY)
* @return ancho
*/
unsigned Tape::width() const
{
    return m_sizeY;
}

/**
* @brief Obtiene la altura (sizeX)
* @return alto
*/
unsigned Tape::height() const
{
    return m_sizeX;
}

/**
* @brief Devuelve un carácter representativo para la celda (x,y) (para mostrar por consola).
*        Por defecto: ' ' para color 0, '0'..'9' para los demás.
* @param x coordenada X
* @param y coordenada Y
* @return char para representar la celda
*/
char Tape::cellChar(unsigned x, unsigned y) const
{
    unsigned c = getColor(x, y);
    if (c == 0u) return ' '; // Color 0 se muestra como espacio
    unsigned d = c % 10u; // Para colores > 9, se muestra el dígito correspondiente (0..9)
    return static_cast<char>('0' + static_cast<int>(d)); // Convierte el dígito a carácter
}

/**
* @brief Visualiza la cinta en flujo (sin hormiga).
* @param os flujo de salida
* @param tape cinta a mostrar
* @return flujo
*/
std::ostream& operator<<(std::ostream& os, Tape const& tape)
{
    // Imprime cada fila de la cinta, usando cellChar para cada celda
    for (unsigned x = 0; x < tape.m_sizeX; ++x) {
        for (unsigned y = 0; y < tape.m_sizeY; ++y) {
            os << tape.cellChar(x, y);
        }
        os << '\n';
    }
    return os;
}
