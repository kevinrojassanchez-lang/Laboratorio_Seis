#include "AnalisisAves.h"
#include <iostream>

namespace EIF201 {

    // Cuenta la cantidad total de nodos de forma recursiva.
    int AnalisisAves::contar(NodoAve* cab) const {
        if (cab == nullptr) {
            return 0;
        }
        return 1 + contar(cab->siguiente); // Paso recursivo
    }

    // suma Acumula el peso de todas las aves en la lista.
    double AnalisisAves::sumaPesos(NodoAve* cab) const {
        if (cab == nullptr) {
            return 0.0; // Caso base
        }
        return cab->peso + sumaPesos(cab->siguiente); // Paso recursivo
    }

    // Cuenta únicamente las aves cuya especie coincide con el parámetro.
    int AnalisisAves::contarEspecie(NodoAve* cab, const std::string& especie) const {
        if (cab == nullptr) {
            return 0; // Caso base
        }

        if (cab->especie == especie) {
            return 1 + contarEspecie(cab->siguiente, especie); // Coincide
        }

        return contarEspecie(cab->siguiente, especie); // No coincide, solo avanza
    }

    // Retorna verdadero inmediatamente si encuentra la especie 
    bool AnalisisAves::existeEspecie(NodoAve* cab, const std::string& especie) const {
        if (cab == nullptr) {
            return false; 
        }
        if (cab->especie == especie) {
            return true; // Caso base de éxito
        }
        return existeEspecie(cab->siguiente, especie); // Paso recursivo
    }

    NodoAve* AnalisisAves::aveMasPesada(NodoAve* cab) const {
        if (cab == nullptr) {
            return nullptr; // Caso base de lista vacía
        }
        return maxAux(cab, cab); // Llama al auxiliar pasando el primer nodo como el mejor inicial
    }

    // Imprime el nodo actual y luego avanza al siguiente.
    void AnalisisAves::imprimirCronologico(NodoAve* cab) const {
        if (cab == nullptr) {
            return; // Caso base: no hace nada
        }

        // Imprime los datos del nodo actual
        std::cout << cab->anillo << "; " << cab->especie << "; " << cab->peso << "; " << cab->sexo << "; " << cab->fecha << "\n";

        imprimirCronologico(cab->siguiente); // Paso recursivo hacia adelante
    }

    // Método público que delega el trabajo al método auxiliar privado.
    void AnalisisAves::imprimirInverso(NodoAve* cab) const {
        imprimirInversoAux(cab);
    }

    // Compara de manera recursiva el nodo actual contra el mejor candidato encontrado hasta ahora.
    NodoAve* AnalisisAves::maxAux(NodoAve* cab, NodoAve* mejor) const {
        if (cab == nullptr) {
            return mejor; // Caso base: se llegó al final, retorna el mejor acumulado
        }

        // Si el nodo actual es más pesado, se vuelve el nuevo "mejor" para la siguiente llamada
        if (cab->peso > mejor->peso) {
            mejor = cab;
        }

        return maxAux(cab->siguiente, mejor); // Paso recursivo
    }

    // imprimirInversoAux: Avanza recursivamente hasta el final de la lista y va imprimiendo al retornar.
    void AnalisisAves::imprimirInversoAux(NodoAve* cab) const {
        if (cab == nullptr) {
            return; // Caso base: fin de la lista, empieza el despliegue de la pila
        }

        imprimirInversoAux(cab->siguiente); // Avanzar primero al resto de la lista

        // Imprimir después del retorno ,así se despliega desde el último nodo al primero
        std::cout << cab->anillo << "; " << cab->especie << "; " << cab->peso << "; " << cab->sexo << "; " << cab->fecha << "\n";
    }

} // namespace EIF201
