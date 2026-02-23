/**
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @file main.cc
 * @brief Programa principal que lee fichero de inicialización y lanza la simulación.
 *
 * Ejecutar:
 *   ./langton2 <fichero-inicializacion>
 *
 * Formato del fichero:
 * Línea 1: sizeX sizeY nColors (Tamaño de la cinta y número de colores de las celdas)
 * Línea 2: TYPE x y orientChar (Tipo, posición inicial y orientación de cada hormiga separadas por ;)
 * Línea 3..n: x y color (Posición y color de las celdas no blancas)
 *
 * Ejemplo:
 * 7 10 4
 * DDII 3 3 > ; IDID 5 7 v
 * 3 4 1
 * 3 5 2
 * 5 5 3
 * 
 * MODIF: construir una clase antInverse que herede de la clase madre y sobreescribe el metodo que mueve
 a la hormiga, para ello el ciclo de colores al terminar secuencia en vez de empezar desde el principio para que sea cíclico, 
 ahora procesa hacia atras (pasa alenultimo color, antepenultimo y asi), debe tener ant una bandera en atributos para saber en que color va, 
 para saber si debe incrementar o decrementar color
 */

#include "Simulator.h"
#include "PatternAnt.h"
#include "colors.h"
#include "AntInverse.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <tuple>
#include <memory>
#include <algorithm>
#include <cctype>
#include <unordered_map>

/**
 * @brief Convierte char de orientación a Ant::Orientation
 */
static Ant::Orientation charToOrient(char c)
{
    switch (c) {
    case '<': return Ant::LEFT;
    case '>': return Ant::RIGHT;
    case '^': return Ant::UP;
    case 'v': return Ant::DOWN;
    default:
        throw std::invalid_argument("Orientación desconocida: debe ser uno de < > ^ v");
    }
}

/**
 * @brief Convierte el tipo de hormiga a un color ANSI para visualización
 */
static std::string typeToAnsiColor(std::string const& type)
{
    static const std::vector<std::string> palette = {
        RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, ORANGE, LBLUE, LGREEN, GRAY
    };

    // Se usa un mapa estático para asignar un color ANSI a cada tipo de hormiga de forma consistente durante la simulación
    static std::unordered_map<std::string, std::string> assigned;
    static std::size_t nextIndex = 0;

    // Si el tipo ya tiene un color asignado, se devuelve ese color
    auto it = assigned.find(type);
    if (it != assigned.end()) {
        return it->second;
    }

    // Asigna un color de la paleta de forma cíclica según el número de tipos diferentes encontrados
    std::string color = palette[nextIndex % palette.size()]; 
    assigned[type] = color;
    ++nextIndex;
    return color;
}

/**
 * @brief Parsea la lista de hormigas de la línea 2 del fichero de inicialización.
 * @param line entrada
 * @param out vector donde se guardan (type, x, y, orientChar)
 */
static void parseAntsLine(std::string const& line,
                          std::vector<std::tuple<std::string,unsigned,unsigned,char>>& out)
{
    std::istringstream ss(line); // Crea un stream de entrada a partir de la línea para procesarla
    std::string token; // Lee el primer token para verificar que no esté vacío
    std::string remaining = line; // Guarda la línea completa para procesar las hormigas separadas por ';'
    size_t start = 0; // Índice para recorrer la línea y separar las hormigas por ';'

    size_t pos = 0;
    // Procesa cada parte de la línea separada por ';', que representa una hormiga
    while (start < remaining.size()) {
        pos = remaining.find(';', start); // Encuentra el siguiente separador ';' para obtener la parte correspondiente a una hormiga
        std::string part;
        if (pos == std::string::npos) {
            // Si no hay más ';', la parte es el resto de la línea
            part = remaining.substr(start);
            start = remaining.size();
        } else {
            // Si hay un ';', la parte es desde 'start' hasta 'pos'
            part = remaining.substr(start, pos - start);
            start = pos + 1;
        }
        // borrar espacios al inicio y final de part
        auto l = part.find_first_not_of(" \t\n\r");
        if (l == std::string::npos) continue;
        auto r = part.find_last_not_of(" \t\n\r");
        part = part.substr(l, r - l + 1);

        // Si la parte está vacía, continuar con la siguiente
        if (part.empty()) continue;
        // ahora part contiene algo como "DDII 3 3 >"
        std::istringstream ps(part);
        std::string type;
        unsigned x, y;
        char orientChar;
        // Lee el tipo, posición y orientación de la hormiga desde la parte procesada
        if (!(ps >> type >> x >> y >> orientChar)) {
            // Si no se pueden leer los datos de la hormiga, lanzar una excepción indicando que la especificación es incorrecta
            throw std::invalid_argument("Especificación de Ant no válida: " + part);
        }
        // Agrega la información de la hormiga al vector de salida como (type, x, y, orientChar)
        out.emplace_back(type, x, y, orientChar);
    }
}


/**
* @brief Función principal que inicia la simulación de las hormigas de Langton.
*/
int main(int argc, char* argv[])
{
    // Verificar que se ha proporcionado un fichero de inicialización
    if (argc < 2) {
        std::cerr << "Como ejecutar: " << argv[0] << " <fichero-inicializacion>\n";
        return 1;
    }

    // Abrir el fichero de inicialización
    std::string filename = argv[1];
    std::ifstream ifs(filename);
    // Verificar que el fichero se ha abierto correctamente
    if (!ifs) {
        std::cerr << "No se pudo abrir el fichero: " << filename << '\n';
        return 1;
    }

    // Leer el tamaño del tablero
    unsigned sizeX = 0, sizeY = 0, nColors = 0;
    if (!(ifs >> sizeX >> sizeY >> nColors)) {
        // Si no se pueden leer los parámetros de la cinta, mostrar un error
        std::cerr << "Formato inválido en la línea 1 (sizeX sizeY nColors)\n";
        return 1;
    }

    // leer resto de la línea (hasta una línea nueva) y luego la línea 2 completa
    std::string dummy;
    std::getline(ifs, dummy); // limpiar el resto de la línea 1
    std::string line2;
    if (!std::getline(ifs, line2)) {
        // Si no se puede leer la línea 2 con la información de las hormigas, mostrar un error
        std::cerr << "Falta la línea 2 con la lista de hormigas\n";
        return 1;
    }

    // Parsear la línea 2 para obtener la información de las hormigas
    std::vector<std::tuple<std::string,unsigned,unsigned,char>> antSpecs;
    try {
        parseAntsLine(line2, antSpecs); 
    } catch (std::exception const& e) {
        // Si ocurre un error al parsear la línea de hormigas, mostrar el mensaje de error
        std::cerr << "Error parseando línea de hormigas: " << e.what() << '\n';
        return 1;
    }

    // Leer las celdas con color != 0 para inicializar la cinta
    std::vector<std::tuple<unsigned,unsigned,unsigned>> colored;
    unsigned cx, cy, cc;
    while (ifs >> cx >> cy >> cc) {
        // Agrega la información de las celdas coloreadas al vector de salida como (x, y, color)
        colored.emplace_back(cx, cy, cc);
    }

    try {
        // Crear el simulador con el tamaño de la cinta y número de colores
        Simulator sim(sizeX, sizeY, nColors);

        // Crear las hormigas según la especificación y añadirlas al simulador
        for (auto const & spec : antSpecs) {
            // Extrae el tipo, posición y orientación de la hormiga desde la especificación
            std::string type = std::get<0>(spec);
            unsigned ax = std::get<1>(spec);
            unsigned ay = std::get<2>(spec);
            char oc = std::get<3>(spec);
            Ant::Orientation orient = charToOrient(oc);

            // Asigna un color ANSI a la hormiga según su tipo para visualización
            std::string ansi = typeToAnsiColor(type);
            // Crea una hormiga patrón con la información extraída y el color ANSI asignado y se la añade al simulador
            auto ant = std::make_unique<PatternAnt>(type, ax, ay, orient, ansi);
            sim.addAnt(std::move(ant));
        }

        // Inicializar las celdas coloreadas en la cinta del simulador
        sim.initializeColoredCells(colored);

        // Interfaz interactiva para ejecutar la simulación paso a paso o por rounds
        std::cout << "Simulación Hormiga de Langton Generalizada\n";
        std::cout << "Opciones:\n";
        std::cout << "  1) Paso a paso (ENTER para avanzar, q+ENTER para salir)\n";
        std::cout << "  2) Ejecutar N rondas (0 = hasta que ninguna hormiga se mueva)\n";
        std::cout << "Elige modo (1 o 2): ";

        // Leer la opción del usuario para elegir el modo de ejecución
        int modo = 1; 
        // Por defecto modo paso a paso
        if (!(std::cin >> modo)) {
            std::cin.clear();
            modo = 1;
        }
        // Limpiar el resto de la línea después de leer la opción
        std::string rest; 
        std::getline(std::cin, rest);

        // El modo 2 que es ejecutar N rondas o hasta el final
        if (modo == 2) {
            std::cout << "Introduce número de rondas a ejecutar (0 = hasta el final): ";
            unsigned N = 0;
            if (!(std::cin >> N)) N = 0; // Si no se introduce un número válido, se ejecuta hasta el final
            std::getline(std::cin, rest); // Limpiar el resto de la línea después de leer el número de rondas

            unsigned executed = 0;
            while (N == 0 || executed < N) {
                // Ejecutar un bloque de rondas (máximo 100 para no saturar la salida) o el resto si es menor que 100
                unsigned toRun = (N == 0) ? 100u : std::min<unsigned>(100u, N - executed);
                unsigned ran = sim.runRounds(toRun == 0 ? 0 : toRun); // Ejecuta el número de rondas especificado
                executed += ran; // Incrementa el contador de rondas ejecutadas 
                sim.display(); // Muestra el estado actual de la simulación después de ejecutar las rondas
                if (ran == 0) break; // Si no se ejecutó ninguna ronda (todas las hormigas inactivas), se termina la simulación
                if (N == 0) {
                    // En modo infinito, preguntar al usuario si desea continuar después de cada bloque de rondas ejecutadas
                    std::cout << "Continuar? (ENTER = continuar  /  q + ENTER = salir): ";
                    std::string s;
                    std::getline(std::cin, s);
                    if (!s.empty() && s[0] == 'q') break; // Si el usuario decide salir, se termina la simulación
                }
            }
        } else {
            // El modo 1 que es paso a paso
            std::cout << "Modo paso a paso. Pulsa ENTER para avanzar, 'q' + ENTER para salir.\n";
            while (true) { // Bucle infinito para ejecutar la simulación paso a paso hasta que el usuario decida salir o ninguna hormiga se mueva
                sim.display(); // Muestra el estado actual de la simulación antes de cada paso
                std::cout << "Pulsa ENTER para avanzar una ronda (mover todas las hormigas), 'q' + ENTER para salir: ";
                std::string input; // Lee la entrada del usuario para avanzar o salir
                std::getline(std::cin, input);
                if (!input.empty() && input[0] == 'q') {
                    // Si el usuario decide salir, se muestra un mensaje y se termina la simulación
                    std::cout << "Simulación parada por el usuario.\n";
                    break;
                }
                unsigned moved = sim.stepAll(); // Ejecuta un paso para todas las hormigas y obtiene el número de hormigas que se movieron
                if (moved == 0) {
                    // Si ninguna hormiga se movió, se muestra un mensaje indicando que la simulación ha terminado y se sale del bucle
                    sim.display();
                    std::cout << "Ninguna hormiga se ha movido (todas están inactivas). Simulación terminada.\n";
                    break;
                }
            }
        }

        // Después de terminar la simulación, preguntar al usuario si desea guardar el estado actual en un fichero
        std::cout << "¿Quieres guardar el estado de la simulación en fichero? (s/n): ";
        std::string respuesta; // Lee la respuesta del usuario
        std::getline(std::cin, respuesta);
        if (respuesta.empty()) std::getline(std::cin, respuesta); // Si la respuesta está vacía, se vuelve a leer para asegurarse de obtener una respuesta válida
        if (!respuesta.empty() && (respuesta[0] == 's' || respuesta[0] == 'S')) {
            // Si el usuario decide guardar, se le pide el nombre del fichero de salida y se intenta guardar el estado de la simulación en ese fichero
            std::cout << "Nombre de fichero de salida: ";
            std::string out;
            std::getline(std::cin, out);
            if (out.empty()) out = "salida.txt"; // Si no se introduce un nombre de fichero, se usa "salida.txt" por defecto
            if (sim.saveState(out)) {
                // Si el estado se guardó correctamente
                std::cout << "Estado guardado en " << out << '\n';
            } else {
                // Si hubo un error al guardar el estado
                std::cout << "Error guardando en " << out << '\n';
            }
        }
    } catch (std::exception const& e) {
        // Si ocurre cualquier excepción durante la configuración o ejecución de la simulación
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}