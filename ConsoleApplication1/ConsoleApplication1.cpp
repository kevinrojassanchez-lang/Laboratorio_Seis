#include <iostream>
#include "Bitacora.h"
#include "AnalisisAves.h"
#include "NodoAve.h"

int main() {
    // Nota: Asegúrate de crear la carpeta llamada 'datos' en el directorio de ejecución
    std::string rutaArchivo = "datos/anillamientos.txt";
    EIF201::Bitacora bitacora(rutaArchivo);
    EIF201::AnalisisAves analizador;
    EIF201::NodoAve* cabezaLista = nullptr;

    std::cout << "--- 1. Registro de aves (Persistencia de archivos) ---\n";
    // Insertamos registros válidos
    bitacora.registrarAve("A-101", "Garza Tigre", 450.5, 'M', "20-05-2026");
    bitacora.registrarAve("A-102", "Colibri", 12.3, 'H', "20-05-2026");
    bitacora.registrarAve("A-103", "Garza Tigre", 510.2, 'H', "21-05-2026");
    bitacora.registrarAve("A-104", "Tucan", 320.0, 'X', "21-05-2026");

    std::cout << "Aves registradas exitosamente en: " << rutaArchivo << "\n\n";

    std::cout << "--- 2. Carga defensiva con validacion ---\n";
    // Carga los datos analizando cadenas y discriminando registros corruptos
    int cargadas = bitacora.cargarValidas(cabezaLista);

    std::cout << "Registros Validos Cargados: " << bitacora.getValidas() << "\n";
    std::cout << "Registros Descartados/Corruptos: " << bitacora.getDescartadas() << "\n";
    std::cout << "Total nodos agregados a memoria: " << cargadas << "\n\n";

    std::cout << "--- 3. Analisis recursivo del historial (Modulo B) ---\n";

    // Operación 1: Contar recursivo
    std::cout << "Cantidad total de aves (recursivo): " << analizador.contar(cabezaLista) << "\n";

    // Operación 2: Suma de pesos
    std::cout << "Peso acumulado total: " << analizador.sumaPesos(cabezaLista) << " gramos\n";

    // Operación 3: Contar Especie
    std::string especieBuscar = "Garza Tigre";
    std::cout << "Aves de la especie '" << especieBuscar << "': "
        << analizador.contarEspecie(cabezaLista, especieBuscar) << "\n";

    // Operación 4: Existe Especie (Cortocircuito)
    std::cout << "Existe la especie 'Tucan': "
        << (analizador.existeEspecie(cabezaLista, "Tucan") ? "SI" : "NO") << "\n";
    std::cout << "Existe la especie 'Aguila': "
        << (analizador.existeEspecie(cabezaLista, "Aguila") ? "SI" : "NO") << "\n";

    // Operación 5: Ave más pesada
    EIF201::NodoAve* masPesada = analizador.aveMasPesada(cabezaLista);
    if (masPesada != nullptr) {
        std::cout << "Ave mas pesada detectada: " << masPesada->especie
            << " con un peso de " << masPesada->peso << "g (Anillo: " << masPesada->anillo << ")\n\n";
    }
    else {
        std::cout << "No hay aves registradas para calcular el peso maximo.\n\n";
    }

    // Operación 6: Impresión Cronológica (Orden de Lectura)
    std::cout << "--- Impresion cronologico ---\n";
    analizador.imprimirCronologico(cabezaLista);
    std::cout << "\n";

    // Operación 7: Impresión Inversa (Despliegue de Pila)
    std::cout << "--- Impresion inversa ---\n";
    analizador.imprimirInverso(cabezaLista);
    std::cout << "\n";

    std::cout << " Liberacion de memoria de la lista \n";
    // Llamada obligatoria por el cliente usando el método estático
    EIF201::Bitacora::liberarLista(cabezaLista);

    if (cabezaLista == nullptr) {
        std::cout << "Memoria liberada correctamente. Puntero cabeza seteado en nullptr.\n";
    }

    return 0;
}

