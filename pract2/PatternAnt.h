/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file PatternAnt.h
 * @brief Implementación de un tipo de hormiga definido por una cadena de D/I. Es una clase derivada de Ant que funciona de forma que
 * si la celda actual tiene color c, mirar pattern[c % pattern.size()] y girar a la derecha o izquierda. Después, actualizar el color de la celda según ruleChangeColor.
 */

#ifndef PATTERN_ANT_H
#define PATTERN_ANT_H

#include "Ant.h"
#include <string>

/**
 * @brief Hormiga cuyo comportamiento viene definido por un patrón de D/I.
 */
class PatternAnt : public Ant {
public:
    /**
     * @brief Construye la hormiga patrón.
     * @param typeName cadena de D/I que define el comportamiento por color (por ejemplo "DI", "DDII")
     * @param x coordenada X inicial
     * @param y coordenada Y inicial
     * @param orient orientación inicial
     * @param ansiColorCode cadena con prefijo ANSI para color en pantalla (por ejemplo "\033[31m")
     */
    PatternAnt(std::string const& typeName,
               unsigned x, unsigned y,
               Orientation orient,
               std::string const& ansiColorCode = "");

    virtual ~PatternAnt() = default;

    /**
     * @brief Implementación del movimiento específico.
     *        - lee color actual
     *        - gira según pattern[color % pattern.size()]
     *        - actualiza color (por defecto cycleColor)
     *        - avanza (si puede)
     * @param tape referencia a la cinta donde está la hormiga
     */
    virtual bool step(Tape & tape) override;

    /**
     * @brief Devuelve el color ANSI asignado para visualización.
     */
    virtual std::string ansiColor() const override;

protected:
    // Variables internas para almacenar el patrón y el color ANSI
    std::string m_pattern;
    std::string m_ansiColor;
};

#endif