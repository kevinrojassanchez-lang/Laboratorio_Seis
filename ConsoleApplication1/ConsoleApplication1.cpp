#include <iostream>
#include <string>

#include "Bitacora.h"
#include "AnalisisAves.h"
#include "NodoAve.h"

using namespace std;

int main() {
    // Archivo donde se almacenan los registros
    string rutaArchivo = "datos/anillamientos.txt";

    // Objetos principales del sistema
    EIF201::Bitacora bitacora(rutaArchivo);
    EIF201::AnalisisAves analizador;
    EIF201::NodoAve* cabezaLista = nullptr;

    int opcion;

    do {
        system("cls");

        cout << "\n+-----------------------------------+\n";
        cout << "      SISTEMA DE ANALISIS DE AVES\n";
        cout << "+-----------------------------------+\n";
        cout << "1. Registrar nueva ave\n";
        cout << "2. Cargar registros validos\n";
        cout << "3. Cantidad total de aves\n";
        cout << "4. Peso acumulado total\n";
        cout << "5. Contar aves por especie\n";
        cout << "6. Verificar si existe una especie\n";
        cout << "7. Mostrar ave mas pesada\n";
        cout << "8. Imprimir cronologicamente\n";
        cout << "9. Imprimir en orden inverso\n";
        cout << "10. Liberar memoria\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {

        case 1: {
            string anillo;
            string especie;
            string fecha;
            double peso;
            char sexo;

            cout << "\nCodigo del anillo: ";
            getline(cin, anillo);

            cout << "Especie: ";
            getline(cin, especie);

            cout << "Peso (gramos): ";
            cin >> peso;
            cin.ignore();

            cout << "Sexo (M = Macho, H = Hembra): ";
            cin >> sexo;
            cin.ignore();

            cout << "Fecha (dd-mm-aaaa): ";
            getline(cin, fecha);

            // Guardar en el archivo
            bitacora.registrarAve(anillo, especie, peso, sexo, fecha);

            // Liberar la lista actual
            EIF201::Bitacora::liberarLista(cabezaLista);

            // Volver a cargar desde el archivo
            bitacora.cargarValidas(cabezaLista);

            cout << "\nAve registrada exitosamente y cargada en memoria.\n";
            system("pause");
            break;
        }

        case 2: {
            // Si ya había una lista cargada, se libera primero
            EIF201::Bitacora::liberarLista(cabezaLista);

            int cargadas = bitacora.cargarValidas(cabezaLista);

            cout << "\nRegistros validos cargados: "
                << bitacora.getValidas() << endl;
            cout << "Registros descartados: "
                << bitacora.getDescartadas() << endl;
            cout << "Total de nodos agregados: "
                << cargadas << endl;
            system("pause");
            break;
        }

        case 3:
            cout << "\nCantidad total de aves: "
                << analizador.contar(cabezaLista) << endl;
            system("pause");
            break;

        case 4:
            cout << "\nPeso acumulado total: "
                << analizador.sumaPesos(cabezaLista)
                << " gramos" << endl;
            system("pause");
            break;

        case 5: {
            string especieBuscar;

            cout << "\nIngrese la especie a buscar: ";
            getline(cin, especieBuscar);

            cout << "Cantidad de aves de la especie '"
                << especieBuscar
                << "': "
                << analizador.contarEspecie(cabezaLista, especieBuscar)
                << endl;
            system("pause");
            break;
        }

        case 6: {
            string especieBuscar;

            cout << "\nIngrese la especie a verificar: ";
            getline(cin, especieBuscar);

            if (analizador.existeEspecie(cabezaLista, especieBuscar)) {
                cout << "La especie SI existe en la lista.\n";
            }
            else {
                cout << "La especie NO existe en la lista.\n";
            }
            system("pause");
            break;
        }

        case 7: {
            EIF201::NodoAve* masPesada =
                analizador.aveMasPesada(cabezaLista);

            if (masPesada != nullptr) {
                cout << "\nAve mas pesada detectada:\n";
                cout << "Especie: " << masPesada->especie << endl;
                cout << "Peso: " << masPesada->peso << " gramos" << endl;
                cout << "Anillo: " << masPesada->anillo << endl;
            }
            else {
                cout << "\nNo hay aves registradas.\n";
            }
            system("pause");
            break;
        }

        case 8:
            cout << "\n--- IMPRESION CRONOLOGICA ---\n";
            analizador.imprimirCronologico(cabezaLista);
            system("pause");
            break;

        case 9:
            cout << "\n--- IMPRESION INVERSA ---\n";
            analizador.imprimirInverso(cabezaLista);
            system("pause");
            break;

        case 10:
            EIF201::Bitacora::liberarLista(cabezaLista);
            cout << "\nMemoria liberada correctamente.\n";
            system("pause");
            break;

        case 0:
            cout << "\nSaliendo del sistema...\n";
            break;

        default:
            cout << "\nOpcion invalida.\n";
            system("pause");
        }

    } while (opcion != 0);

    // Liberacion final de memoria antes de terminar
    EIF201::Bitacora::liberarLista(cabezaLista);

    return 0;
}

