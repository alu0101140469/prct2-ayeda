/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file Ant.h
 * @brief Clase abstracta base Ant que define la interfaz para hormigas
 * Las hormigas derivadas deben implementar step(Tape&).
 */

#ifndef ANT_H
#define ANT_H

#include <iosfwd>
#include <string>

class Tape; // forward declaration 
// se usa para evitar incluir Tape.h aquí, ya que Ant solo lo necesita en el método step().

// Clase abstracta que representa una hormiga sobre una cinta.
class Ant {
public:
    // Orientacion de la hormiga: Izquierda (0), Derecha (1), Arriba (2), Abajo (3)
    enum Orientation { LEFT = 0, RIGHT = 1, UP = 2, DOWN = 3 };

    /**
     * @brief Construye la hormiga en (x,y) con orientación (orient).
     * @param x coordenada X inicial
     * @param y coordenada Y inicial
     * @param orient orientación inicial (LEFT, RIGHT, UP, DOWN)
     * @param typeName nombre del tipo de hormiga (DI, DDII, etc)
     */
    Ant(unsigned x, unsigned y, Orientation orient, std::string const& typeName);

    /**
     * @brief Destructor virtual que sirve destruir correctamente objetos de clases derivadas a través de punteros a Ant.
     */
    virtual ~Ant() = default;

    /**
     * @brief Realiza el movimiento según el tipo de hormiga.
     * @param tape referencia a la cinta donde está la hormiga
     * @return true si el paso se realizó y la hormiga quedó dentro de la cinta,
     *         false si el paso no se puede realizar porque implicaría salir de la cinta
     *         (en ese caso la hormiga no se mueve y la simulación debe terminar).
     */
    virtual bool step(Tape & tape) = 0;

    /**
     * @brief Obtiene la coordenada X actual de la hormiga.
     */
    unsigned x() const;

    /**
     * @brief Obtiene la coordenada Y actual de la hormiga.
     */
    unsigned y() const;

    /**
     * @brief Obtiene la orientación actual.
     */
    Orientation orient() const;

    /**
     * @brief Obtiene el tipo de hormiga (DI, DDII, etc).
     * @return string con el nombre del tipo de hormiga
     */
    std::string const& type() const;

    /**
     * @brief Representación de la hormiga como carácter según orientación: <, >, ^, v.
     * @return char con el símbolo de la hormiga
     */
    char symbol() const;

    /**
     * @brief Devuelve la cadena ANSI con el color asignado (por ejemplo "\033[31m").
     *        Por defecto devuelve cadena vacía (sin color).
     */
    virtual std::string ansiColor() const;

protected:
    // Representación interna de la posición y orientación de la hormiga.
    int m_x;
    int m_y;
    Orientation m_orient;
    std::string m_typeName; // Nombre del tipo de hormiga (DI, DDII, etc)

    void turnLeft();
    void turnRight();
};

#endif