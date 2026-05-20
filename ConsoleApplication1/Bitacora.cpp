#include "Bitacora.h"
#include <fstream>
#include <sstream>

namespace EIF201 {

    Bitacora::Bitacora(const std::string& ruta)
        : ruta_(ruta), validas_(0), descartadas_(0) {
    }

    // registrarAve: Escribe los campos separados por punto y coma al final del archiv
    bool Bitacora::registrarAve(const std::string& anillo, const std::string& especie, double peso, char sexo, const std::string& fecha) {
        std::ofstream archivo(ruta_, std::ios::app);
        if (!archivo.is_open()) {
            return false;
        }

        archivo << anillo << ";" << especie << ";" << peso << ";" << sexo << ";" << fecha << "\n";
        archivo.close();
        return true;
    }

    // Carga todas las líneas e inserta al final para preservar el orden cronológico.
    int Bitacora::cargarTodas(NodoAve*& cabeza) {
        std::ifstream archivo(ruta_);
        if (!archivo.is_open()) {
            cabeza = nullptr;
            return 0;
        }

        int contador = 0;
        std::string linea;
        NodoAve* ultimo = nullptr;

        while (std::getline(archivo, linea)) {
            std::stringstream ss(linea);
            std::string anillo, especie, pesoStr, sexoStr, fecha;

            // Extrae los 5 campos delimitados
            if (std::getline(ss, anillo, ';') &&
                std::getline(ss, especie, ';') &&
                std::getline(ss, pesoStr, ';') &&
                std::getline(ss, sexoStr, ';') &&
                std::getline(ss, fecha, ';')) {

                // Conversión directa usando stringstream
                std::stringstream converter(pesoStr);
                double peso = 0.0;
                converter >> peso;

                char sexo = sexoStr.empty() ? 'X' : sexoStr[0];

                // Construcción dinámica del nodo
                NodoAve* nuevo = new NodoAve(anillo, especie, peso, sexo, fecha);

                if (cabeza == nullptr) {
                    cabeza = nuevo;
                }
                else {
                    ultimo->siguiente = nuevo;
                }
                ultimo = nuevo;
                contador++;
            }
        }
        archivo.close();
        return contador;
    }

    // cargarValidas
    int Bitacora::cargarValidas(NodoAve*& cabeza) {
        std::ifstream archivo(ruta_);
        if (!archivo.is_open()) {
            cabeza = nullptr;
            return 0;
        }

        std::string linea;
        NodoAve* ultimo = nullptr;

        while (std::getline(archivo, linea)) {
            // Validación Línea vacía
            if (linea.empty()) {
                descartadas_++;
                continue;
            }

            std::stringstream ss(linea);
            std::string anillo, especie, pesoStr, sexoStr, fecha;

            // Validación, Extracción completa de los 5 campos
            if (!(std::getline(ss, anillo, ';') &&
                std::getline(ss, especie, ';') &&
                std::getline(ss, pesoStr, ';') &&
                std::getline(ss, sexoStr, ';') &&
                std::getline(ss, fecha, ';'))) {
                descartadas_++;
                continue;
            }

            // Validación 3: Analizar manualmente si pesoStr es un número decimal positivo válido
            if (pesoStr.empty()) {
                descartadas_++;
                continue;
            }

            bool esDecimalValido = true;
            int puntos = 0;
            for (size_t i = 0; i < pesoStr.length(); i++) {
                char c = pesoStr[i];
                if (c == '.') {
                    puntos++;
                    if (puntos > 1) { // No puede tener más de un punto decimal
                        esDecimalValido = false;
                        break;
                    }
                }
                else if (c < '0' || c > '9') { // Debe ser estrictamente un dígito
                    esDecimalValido = false;
                    break;
                }
            }

            if (!esDecimalValido) {
                descartadas_++;
                continue;
            }

            // Convertir el string validado a double de forma segura con un stream auxiliar
            std::stringstream convertirPeso(pesoStr);
            double peso = 0.0;
            convertirPeso >> peso;

            if (peso <= 0.0) {
                descartadas_++;
                continue;
            }

            // Sexo (Debe ser un único carácter y ser 'M', 'H' o 'X')
            if (sexoStr.length() != 1) {
                descartadas_++;
                continue;
            }

            char sexo = sexoStr[0];
            if (sexo != 'M' && sexo != 'H' && sexo != 'X') {
                descartadas_++;
                continue;
            }

            // Si superó todos los filtros, se inserta al final de la lista de forma segura
            NodoAve* nuevo = new NodoAve(anillo, especie, peso, sexo, fecha);
            if (cabeza == nullptr) {
                cabeza = nuevo;
            }
            else {
                ultimo->siguiente = nuevo;
            }
            ultimo = nuevo;
            validas_++;
        }

        archivo.close();
        return validas_;
    }

    // Métodos de acceso para los contadores
    int Bitacora::getValidas() const {
        return validas_;
    }

    int Bitacora::getDescartadas() const {
        return descartadas_;
    }

    // liberarLista: Recorre liberando memoria secuencialmente.
    void Bitacora::liberarLista(NodoAve*& cabeza) {
        NodoAve* actual = cabeza;
        while (actual != nullptr) {
            NodoAve* temporal = actual;
            actual = actual->siguiente;
            delete temporal;
        }
        cabeza = nullptr;
    }

} // namespace EIF201