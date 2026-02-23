/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file Tape.h
 * @brief Definición de la clase Tape (cinta bidimensional con celdas de n colores)
 */

#ifndef TAPE_H
#define TAPE_H

#include <iosfwd>
#include <string>
#include <vector>

// Representa la cinta bidimensional de la hormiga de Langton 
// con celdas que almacenan un color (0..nColors-1).
class Tape {
public:
    /**
     * @brief Construye una cinta sizeX x sizeY con nColors colores, inicialmente todas en color 0.
     * @param sizeX número de filas (alto)
     * @param sizeY número de columnas (ancho)
     * @param nColors número de colores (0..nColors-1)
     */
    Tape(unsigned sizeX, unsigned sizeY, unsigned nColors);

    /**
     * @brief Devuelve true si (x,y) está dentro de la cinta.
     */
    bool isInside(int x, int y) const;

    /**
     * @brief Obtiene el color de la celda (x,y).
     * @throws std::out_of_range si fuera del rango.
     */
    unsigned getColor(unsigned x, unsigned y) const;

    /**
     * @brief Fija el color de la celda (x,y).
     * @throws std::out_of_range si fuera del rango.
     */
    void setColor(unsigned x, unsigned y, unsigned color);

    /**
     * @brief Incrementa el color de la celda (x,y) según comportamiento ciclico por defecto.
     *        Implementación por defecto: (color+1) % nColors.
     * @return el nuevo color.
     */
    unsigned cycleColor(unsigned x, unsigned y);

    /**
     * @brief Devuelve el número de colores de la cinta.
     */
    unsigned nColors() const;

    /**
     * @brief Obtiene el ancho (sizeY)
     * @return ancho
     */
    unsigned width() const;

    /**
     * @brief Obtiene la altura (sizeX)
     * @return alto
     */
    unsigned height() const;

    /**
     * @brief Devuelve un carácter representativo para la celda (x,y) (para mostrar por consola).
     *        Por defecto: ' ' para color 0, '0'..'9' para los demás.
     * @param x coordenada X
     * @param y coordenada Y
     * @return char representación textual
     */
    char cellChar(unsigned x, unsigned y) const;

    /**
     * @brief Visualiza la cinta en flujo (sin hormiga).
     * @param os flujo de salida
     * @param tape cinta a mostrar
     * @return flujo
     */
    friend std::ostream& operator<<(std::ostream& os, Tape const& tape);

private:
    // Representación interna de la cinta con un vector de filas, 
    // cada una un vector de celdas booleanas, y el número de colores.
    unsigned m_sizeX; // número de filas
    unsigned m_sizeY; // número de columnas
    unsigned m_ncolors;
    std::vector<std::vector<unsigned>> m_grid; // m_grid[x][y] es el color de la celda (x,y)
};

#endif