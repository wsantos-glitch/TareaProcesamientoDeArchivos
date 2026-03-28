#include <iostream>
#include <fstream> // [TEMA] Librería necesaria para ifstream, ofstream y fstream
#include <string>
#include <cstring>
#include <cstdio>  // Para funciones de sistema como remove y rename
#include <iomanip> // Para dar formato a las notas (ej. 85.5)

using namespace std;

// Estructura fija para que el Acceso Aleatorio funcione correctamente
struct DatosAlumno {
    int id;
    char nombreCompleto[50]; // Usamos char[] para que siempre mida 50 bytes
    float notaFinal;
};

// --- 1. ARCHIVOS DE TEXTO (SECUENCIALES) ---

void crearArchivoTexto() {
    // [TEMA] Modo ios::out (escribir) e ios::trunc (borrar lo anterior si existe)
    ofstream archivoEscritura;
    archivoEscritura.open("C:\\TareaArchivos\\alumnos.txt", ios::out | ios::trunc);

    // [TEMA] Verificación: is_open() comprueba si el archivo se abrió con éxito
    if (archivoEscritura.is_open()) {
        archivoEscritura << "1 Juan_Perez 85.5" << endl;
        archivoEscritura << "2 Ana_Duarte 92.0" << endl;
        archivoEscritura.close(); // Siempre cerrar para guardar cambios
    }
}

void actualizarConTemporal(int idABuscar, float nuevaNota) {
    // [TEMA] Modo ios::in (lectura)
    ifstream archivoOriginal("C:\\TareaArchivos\\alumnos.txt", ios::in);
    ofstream archivoCopia("C:\\TareaArchivos\\temp.txt", ios::out);

    int idLeido;
    string nombreLeido;
    float notaLeida;
    bool alumnoExiste = false; // Variable de control simple

    // [TEMA] Verificación: fail() devuelve verdadero si el archivo no abre
    if (archivoOriginal.fail() || archivoCopia.fail()) {
        cout << "Error: No se pudo acceder a los archivos." << endl;
        return;
    }

    // Lectura secuencial: Lee dato por dato hasta el final
    while (archivoOriginal >> idLeido >> nombreLeido >> notaLeida) {
        if (idLeido == idABuscar) {
            // Escribimos el dato con la nueva nota en la copia
            archivoCopia << idLeido << " " << nombreLeido << " " << nuevaNota << endl;
            alumnoExiste = true;
        } else {
            // Copiamos el dato original sin cambios
            archivoCopia << idLeido << " " << nombreLeido << " " << notaLeida << endl;
        }
    }

    // [TEMA] Verificación: eof() nos dice si terminamos de leer todo el archivo
    if (archivoOriginal.eof()) {
        cout << "Proceso de lectura finalizado." << endl;
    }

    archivoOriginal.close();
    archivoCopia.close();

    // Reemplazamos el archivo viejo por el nuevo actualizado
    remove("C:\\TareaArchivos\\alumnos.txt");
    rename("C:\\TareaArchivos\\temp.txt", "C:\\TareaArchivos\\alumnos.txt");
}

// --- 2. ARCHIVOS BINARIOS Y ACCESO ALEATORIO ---

void gestionarBinario() {
    // [TEMA] Modos ios::binary (datos puros) e ios::app (escribir al final)
    fstream archivoDatos;
    archivoDatos.open("C:\\TareaArchivos\\alumnos.dat", ios::out | ios::binary | ios::app);

    DatosAlumno registro;
    registro.id = 10;
    strcpy(registro.nombreCompleto, "Luis_Gomez");
    registro.notaFinal = 78.0;

    // Escribimos la estructura completa como un bloque de bytes
    archivoDatos.write((char*)&registro, sizeof(DatosAlumno));
    
    // [TEMA] tellp(): Indica en qué posición (byte) quedó el cursor de escritura
    cout << "El archivo binario mide ahora: " << archivoDatos.tellp() << " bytes." << endl;
    archivoDatos.close();

    // LECTURA ALEATORIA
    archivoDatos.open("C:\\TareaArchivos\\alumnos.dat", ios::in | ios::binary);
    
    // [TEMA] seekg(): Salta directamente al inicio del archivo (Acceso Aleatorio)
    archivoDatos.seekg(0, ios::beg);
    
    // [TEMA] Lectura secuencial binaria: Lee bloque por bloque
    while (archivoDatos.read((char*)&registro, sizeof(DatosAlumno))) {
        cout << "ID: " << registro.id << " Nombre: " << registro.nombreCompleto << endl;
        // [TEMA] tellg(): Indica en qué posición (byte) está el cursor de lectura
        cout << "Leido hasta el byte: " << archivoDatos.tellg() << endl;
    }
    
    // [TEMA] Verificación: good() confirma que no hay errores en el flujo
    if (archivoDatos.good()) {
        cout << "Estado del archivo: Saludable." << endl;
    }
    archivoDatos.close();
}

int main() {
    crearArchivoTexto();
    actualizarConTemporal(1, 98.5);
    gestionarBinario();
    return 0;
}