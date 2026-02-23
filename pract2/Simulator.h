/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file Simulator.h
 * @brief Definición de la clase Simulator que usa Tape y Ant para gestionar la simulación de varias hormigas.
 */

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Ant.h"
#include "Tape.h"
#include <vector>
#include <memory>
#include <string>

/**
 * @brief Gestiona la simulación y contiene una Tape y conjunto de Ants, y controla los pasos.
 */
class Simulator {
public:
    /**
     * @brief Crea un simulador dado el tamaño de la cinta, número de colores y hormiga inicial.
     * @param sizeX ancho de la cinta
     * @param sizeY alto de la cinta
     * @param nColors número de colores en la cinta (0 = infinito)
     */
    Simulator(unsigned sizeX, unsigned sizeY, unsigned nColors);

    /**
     * @brief Añade una hormiga ya creada
     * @param ant puntero a la hormiga a añadir
     */
    void addAnt(std::unique_ptr<Ant> ant);

    /**
     * @brief Inicializa la cinta con celdas no blancas (x,y,color).
     * @param cells vector (x,y,color) para inicializar celdas específicas no blancas.
     */
    void initializeColoredCells(const std::vector<std::tuple<unsigned,unsigned,unsigned>>& cells);

    /**
     * @brief Ejecuta un paso de la simulación para todas las hormigas.
      * @return número de hormigas que se pudieron mover
      *
      * Si una hormiga intenta salir de la cinta su step devuelve false,
      * quedando inactiva para el resto de la simulación.
      */
    unsigned stepAll();

    /**
     * @brief Ejecuta N rounds (N==0 hasta que ninguna hormiga se mueva).
     * @return número de rounds efectivamente ejecutados
     */
    unsigned runRounds(unsigned rounds);

    /**
     * @brief Visualiza la cinta y las hormigas por consola (usa colores ANSI si se asignaron).
     */
    void display() const;

    /**
     * @brief Guarda el estado actual en un fichero
     * @param filename nombre de fichero de salida
     * @return true si se guardó correctamente
     */
    bool saveState(const std::string& filename) const;

    /**
     * @brief Devuelve la cinta actual (solo lectura) para que las hormigas puedan consultarla.
     */
    Tape const& tape() const;

private:
    Tape m_tape; // La cinta donde se mueven las hormigas
    std::vector<std::unique_ptr<Ant>> m_ants; // Las hormigas en la simulación
    std::vector<bool> m_antActive; // Indica si cada hormiga sigue activa y no ha salido de la cinta
    unsigned m_roundCount; // Contador de rounds ejecutados
};

#endif