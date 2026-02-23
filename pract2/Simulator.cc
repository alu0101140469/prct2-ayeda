/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file Simulator.cc
 * @brief Implementación de Simulator que usa Tape y Ant para gestionar la simulación de varias hormigas.
 */

#include "Simulator.h"
#include "PatternAnt.h"
#include "colors.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <string>

/**
 * @brief Crea un simulador dado el tamaño de la cinta, número de colores y hormiga inicial.
 * @param sizeX ancho de la cinta
 * @param sizeY alto de la cinta
 * @param nColors número de colores en la cinta (0 es infinito)
*/
Simulator::Simulator(unsigned sizeX, unsigned sizeY, unsigned nColors)
    : m_tape(sizeX, sizeY, nColors), m_roundCount(0)
{
}

/**
 * @brief Añade una hormiga ya creada
 * @param ant puntero a la hormiga a añadir
 */
void Simulator::addAnt(std::unique_ptr<Ant> ant)
{
    if (!ant) return;
    // verificar posición inicial dentro de la cinta
    int ax = static_cast<int>(ant->x()); // Convertir a int para evitar problemas con unsigned en isInside
    int ay = static_cast<int>(ant->y());
    if (!m_tape.isInside(ax, ay)) { 
        // Si la posición inicial de la hormiga está fuera de la cinta, lanzamos una excepción
        throw std::invalid_argument("Simulator::addAnt: la posición inicial de la hormiga está fuera de la cinta");
    }
    // Añade la hormiga al vector de hormigas y marca que está activa
    m_antActive.push_back(true);
    m_ants.push_back(std::move(ant));
}

/**
 * @brief Inicializa la cinta con celdas no blancas (x,y,color).
 * @param cells vector (x,y,color) para inicializar celdas específicas no blancas.
 */
void Simulator::initializeColoredCells(const std::vector<std::tuple<unsigned,unsigned,unsigned>>& cells)
{
    // Inicializa las celdas especificadas en el vector cells, que contiene (x,y,color)
    for (auto const & t : cells) {
        unsigned x = std::get<0>(t); // Extrae la coordenada X de la tupla
        unsigned y = std::get<1>(t); // Extrae la coordenada Y de la tupla
        unsigned c = std::get<2>(t); // Extrae el color de la tupla
        if (m_tape.isInside(static_cast<int>(x), static_cast<int>(y))) {
            if (c < m_tape.nColors()) { // Verifica que el color es válido para la cinta
                m_tape.setColor(x, y, c); // Establece el color de la celda (x,y) en la cinta
            }
        }
    }
}

/**
 * @brief Ejecuta un paso de la simulación para todas las hormigas.
 * @return número de hormigas que se pudieron mover
 *
 * Si una hormiga intenta salir de la cinta su step devuelve false,
 * quedando inactiva para el resto de la simulación.
 */
unsigned Simulator::stepAll()
{
    unsigned moved = 0; // Contador de hormigas que se movieron en este paso
    for (size_t i = 0; i < m_ants.size(); ++i) { 
        if (!m_antActive[i]) continue; // Si la hormiga ya está inactiva, saltamos su turno
        bool ok = m_ants[i]->step(m_tape); // Ejecuta el paso de la hormiga i y obtiene si se movió correctamente
        if (!ok) {
            // hormiga intenta salir, se marca como inactiva para el resto de la simulación
            m_antActive[i] = false;
        } else {
            ++moved; // Incrementa el contador de hormigas que se movieron
        }
    }
    ++m_roundCount; // Incrementa el contador de rounds ejecutados
    return moved; // Devuelve el número de hormigas que se movieron en este paso
}

/**
 * @brief Ejecuta N rounds (N==0 hasta que ninguna hormiga se mueva).
 * @return número de rounds efectivamente ejecutados
 */
unsigned Simulator::runRounds(unsigned rounds)
{
    unsigned executed = 0;
    if (rounds == 0) {
        // hasta que ninguna hormiga se mueva
        while (true) {
            unsigned moved = stepAll(); // Ejecuta un paso para todas las hormigas y obtiene el número de hormigas que se movieron
            ++executed; // Incrementa el contador de rounds ejecutados
            if (moved == 0) break; // Si ninguna hormiga se movió, se termina la simulación
        }
    } else {
        for (unsigned i = 0; i < rounds; ++i) { 
            unsigned moved = stepAll(); 
            ++executed;
            if (moved == 0) break;
        }
    }
    return executed; // Devuelve el número de rounds ejecutados
}

/**
 * @brief Convierte un color de celda a su código ANSI de fondo para visualización.
 *        Devuelve cadena vacía si color == 0.
 */
static std::string cellBgColor(unsigned color)
{
    if (color == 0u) return std::string();
    // Paleta basada en los colores disponibles en colors.h
    static const std::vector<std::string> bg = {
        BG_RED,     // color=1
        BG_GREEN,   // color=2
        BG_YELLOW,  // color=3
        BG_BLUE,    // color=4
        BG_MAGENTA, // color=5
        BG_CYAN,    // color=6
        BG_GRAY,    // color=7
        BG_ROSE,    // color=8
        BG_ORANGE,  // color=9
        BG_LBLUE    // color=10
    };
    return bg[(color - 1u) % bg.size()]; // Devuelve el código ANSI de fondo correspondiente
}

/**
 * @brief Reseteo ANSI
 */
static const std::string ANSI_RESET = RESET;

/**
 * @brief Visualiza la cinta y las hormigas por consola (usa colores ANSI si se asignaron).
 */
void Simulator::display() const
{
    unsigned rows = m_tape.height(); // Número de filas (alto) de la cinta
    unsigned cols = m_tape.width(); // Número de columnas (ancho) de la cinta

    std::vector<std::string> gridBg(rows * cols); // Vector para almacenar el código ANSI de fondo de cada celda según su color
    std::vector<std::string> gridFg(rows * cols); // Vector para almacenar el código ANSI de fuente de cada celda
    std::vector<char> gridChar(rows * cols); // Vector para almacenar el carácter a mostrar en cada celda

    // Inicializar fondo y carácter de cada celda según el color de la cinta
    for (unsigned x = 0; x < rows; ++x) {
        for (unsigned y = 0; y < cols; ++y) {
            unsigned c = m_tape.getColor(x, y); // Obtiene el color de la celda (x,y) en la cinta
            std::string bg = cellBgColor(c); // Obtiene el código ANSI de fondo para el color de la celda
            // Para visualización, se muestra el número del color (mod 10) o espacio si es 0
            char ch = (c == 0u) ? ' ' : static_cast<char>('0' + static_cast<int>(c % 10u));
            gridBg[x * cols + y] = bg; // Almacena el código ANSI de fondo para la celda (x,y) en el vector gridBg
            gridChar[x * cols + y] = ch; // Almacena el carácter a mostrar para la celda (x,y) en el vector gridChar
            gridFg[x * cols + y].clear(); // Por defecto no hay color de fuente para las celdas, se asignará solo a las hormigas
        }
    }

    // Colocar las hormigas en la cuadrícula, asignando su símbolo y color de fuente ANSI según su tipo
    for (size_t i = 0; i < m_ants.size(); ++i) {
        auto const& ant = m_ants[i]; // Obtiene la hormiga i
        // Si la posición de la hormiga está fuera de la cinta, se ignora para visualización
        if (!m_tape.isInside(static_cast<int>(ant->x()), static_cast<int>(ant->y()))) continue; 
        unsigned ax = ant->x();
        unsigned ay = ant->y();
        size_t idx = ax * cols + ay; // Calcula el índice en los vectores de la cuadrícula para la posición de la hormiga
        gridChar[idx] = ant->symbol(); // Asigna el símbolo de la hormiga para mostrar en la cuadrícula
        gridFg[idx] = ant->ansiColor(); // Asigna el código ANSI de fuente para la hormiga según su tipo para que se muestre con color
    }

    // Borde superior
    std::cout << '+' << std::string(cols, '-') << '+' << '\n';

    // Mostrar la cuadrícula con los colores de fondo y fuente asignados para cada celda y hormiga
    for (unsigned x = 0; x < rows; ++x) {
        // Mostrar el borde izquierdo de la cuadrícula
        std::cout << '|';
        for (unsigned y = 0; y < cols; ++y) {
            size_t idx = x * cols + y;
            const std::string & bg = gridBg[idx];
            const std::string & fg = gridFg[idx];
            char ch = gridChar[idx]; // Carácter a mostrar para la celda (x,y)

            if (!fg.empty()) {
                // Si hay un color de fuente asignado (hormiga), se muestra el carácter con ese color y luego se resetea el color
                std::cout << fg << ch << ANSI_RESET; 
            } else if (!bg.empty()) {
                // Si no hay color de fuente pero sí un color de fondo, se muestra el carácter con el fondo y luego se resetea el color
                std::cout << bg << ch << ANSI_RESET;
            } else {
                // Si no hay color asignado, se muestra el carácter sin formato
                std::cout << ch;
            }
        }
        // Mostrar el borde derecho de la cuadrícula
        std::cout << '|' << '\n';
    }

    // Borde inferior
    std::cout << '+' << std::string(cols, '-') << '+' << '\n';

    // Se muestra la información de cada hormiga (posición, tipo, símbolo) con su color ANSI si tiene asignado
    std::cout << "Ronda: " << m_roundCount << '\n';
    for (size_t i = 0; i < m_ants.size(); ++i) {
        auto const& ant = m_ants[i];
        bool active = m_antActive[i];
        std::string state = active ? "(Activa) Hormiga" : "(Inactiva) Hormiga"; // Indica si la hormiga está activa o inactiva
        std::string fg = ant->ansiColor(); // Obtiene el código ANSI de fuente para la hormiga según su tipo para mostrar su información con color
        std::string reset = fg.empty() ? "" : ANSI_RESET; // Si la hormiga tiene color asignado, se usará el código de reseteo después de mostrar su información para no afectar al resto de la salida
        std::cout << state << ' ' << i << ": " 
                  << (fg.empty() ? std::string(1, ant->symbol()) // Si no hay color asignado, se muestra el símbolo sin formato
                                : fg + ant->symbol() + reset) // Si hay color asignado, se muestra el símbolo con ese color
                  << " en (" << ant->x() << "," << ant->y() << ") con tipo = " << ant->type() // Muestra la posición, tipo y símbolo de la hormiga con su color asignado si tiene
                  << '\n';
    }
}

/**
 * @brief Guarda el estado actual en un fichero
 * @param filename nombre de fichero de salida
 * @return true si se guardó correctamente
*/
bool Simulator::saveState(const std::string& filename) const
{
    std::ofstream ofs(filename); // Abre el archivo para escritura
    if (!ofs) return false;

    // Línea 1: tamaño de la cinta y número de colores
    ofs << m_tape.width() << ' ' << m_tape.height() << ' ' << m_tape.nColors() << '\n';

    // Línea 2: hormigas separadas por ; con formato 'type x y orient'
    for (size_t i = 0; i < m_ants.size(); ++i) {
        auto const& ant = m_ants[i]; // Obtiene la hormiga i
        char orientChar = '?'; // Carácter para representar la orientación de la hormiga en el archivo
        switch (ant->orient()) { // Convierte la orientación de la hormiga a un carácter para guardar en el archivo
        case Ant::LEFT:  orientChar = '<'; break;
        case Ant::RIGHT: orientChar = '>'; break;
        case Ant::UP:    orientChar = '^'; break;
        case Ant::DOWN:  orientChar = 'v'; break;
        }
        // Guarda el tipo, posición y orientación de la hormiga en el archivo
        ofs << ant->type() << ' ' << ant->x() << ' ' << ant->y() << ' ' << orientChar;
        // Si no es la última hormiga, añade un separador ';'
        if (i + 1 < m_ants.size()) ofs << " ; ";
    }
    ofs << '\n';

    // Siguientes líneas: celdas con color != 0
    for (unsigned x = 0; x < m_tape.height(); ++x) {
        for (unsigned y = 0; y < m_tape.width(); ++y) {
            unsigned c = m_tape.getColor(x, y); // Obtiene el color de la celda (x,y) en la cinta
            if (c != 0u) { 
                // Si el color es diferente de 0, se guarda en el archivo la posición y el color de la celda
                ofs << x << ' ' << y << ' ' << c << '\n';
            }
        }
    }
    return true;
}

/**
 * @brief Devuelve la cinta actual (solo lectura) para que las hormigas puedan consultarla.
 */
Tape const& Simulator::tape() const
{
    return m_tape;
}