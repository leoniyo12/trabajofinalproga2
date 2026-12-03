#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <cctype>
#include "nlohmann/json.hpp"

using namespace std;
using json = nlohmann::json;

class solicitudImpresion{
private: //esto son el id del cliente, el nombre del cliente y el apellido del cliente 
//y correo del cliente
string idSol;
string nomCli;
string apeCli;
string correoCli;

//esto es el nombre de la pieza a impimir, el material que se va aa usar 
//el color al que lo pedira, el porcentaje de relleno y cuantas unidades
string nomPieza;
string material;
string color;
string relleno;
string cantidad;


public:
 
//constructor por defecto
//todos empiezan en "sin datos"
solicitudImpresion(){
    idSol = "Sin datos";
        nomCli = "Sin datos";
        apeCli = "Sin datos";
        correoCli = "Sin datos";
        nomPieza = "Sin datos";
        material = "Sin datos";
        color = "Sin datos";
        relleno = "Sin datos";
        cantidad = "Sin datos";
}

//constructor con parametros

solicitudImpresion(string id, string nombres, string apellidos, string correo, string pieza, string mat, string col, string rell, string cant) {
        idSol = id;
        nomCli = nombres;
        apeCli = apellidos;
        correoCli = correo;
        nomPieza = pieza;
        material = mat;
        color = col;
        relleno = rell;
        cantidad = cant;
 }
// getters que usare 
    string getIdSol() { return idSol; }
    string getNomCli() { return nomCli; }
    string getApeCli() { return apeCli; }
    string getCorreoCli() { return correoCli; }
    string getNomPieza() { return nomPieza; }
    string getMaterial() { return material; }
    string getColor() { return color; }
    string getRelleno() { return relleno; }
    string getCantidad() { return cantidad; }

};
//mayusculas, minisculas, numeros 0 al 9 y guiones bajos, rechaza tildes y simbolos como el - y #
//ejem pasa SOl_001 o pedido12 y rechaza s01 o sol-01
bool validarIdSol(string id) {
    regex patronId(R"(^[A-Za-z0-9_]{4,12}$)");
    return regex_match(id, patronId);
}
//obliga a empezar con una letra, permite entre o y 48 caracteres
// ejem juan perez, azul marino pasan, " juan" no por tener espacio al princiio o con numeros tampoco
bool validarTexto(string texto) {
    regex patronTexto(R"(^[A-Za-z](?:[A-Za-z -]{0,48}[A-Za-z])?$)");
    return regex_match(texto, patronTexto);
}
//nombre del usuario antes de la arroba y exigue un caractes, luego el simbolo @, luego nombre del dominio "gmail" y al final el .com o org(pide mas de dos letras)

bool validarCorreo(string correo) {
    regex patronCorreo(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    return regex_match(correo, patronCorreo);
}
//permite letras, nuemros, puntos guiones bajos y espacios
//ejem carcasa esp32 pasa, a no pasa (muy corto) 
bool validarPieza(string pieza) {
    regex patronPieza(R"(^[A-Za-z0-9._ -]{2,50}$)");
    return regex_match(pieza, patronPieza);
}
//obliga a selecionar si o si una de las 4 palabras 
bool validarMaterial(string material) {
    regex patronMaterial(R"(^(PLA|ABS|PETG|TPU|Resina)$)");
    return regex_match(material, patronMaterial);
}
//verifica que sea entre o y 100 
bool validarRelleno(string relleno) {
    regex patronRelleno(R"(^(100|[1-9]?[0-9])$)");
    return regex_match(relleno, patronRelleno);
}
//verifica que el numero de piezas sea de 1 a 999 
//desde 4 cifras falla 
bool validarCantidad(string cantidad) {
    regex patronCantidad(R"(^[1-9][0-9]{0,2}$)");
    return regex_match(cantidad, patronCantidad);
}

//maneJo del archivo json 

json cargarJArray(string rutaArchivo) { //abrir archivo modo lectura
    ifstream archivo(rutaArchivo);
    json jArray = json::array(); //crea el json vacio 

    if (archivo.is_open()) { //verifica que se haya abierto el archivo
        try {
            archivo >> jArray; //convertir en estructura json 
            if (!jArray.is_array()) { //verifica el paso de arriba y si no lo hace de nuevo
                jArray = json::array();
            }
        }
        catch (...) { 
            jArray = json::array();
        }
        archivo.close();
    }

    return jArray;
}

bool guardarJArray(string rutaArchivo, json jArray) {
    ofstream archivo(rutaArchivo);
    if (!archivo.is_open()) { //comprueba si se pudo crear el arcchivo 
        cerr << "no se pudo abrir el archivo " << rutaArchivo << "\n";
        return false;//si no devuelve false 
    }

    archivo << jArray.dump(4); //espacios para que sea legible 
    archivo.close();//ciera el archivo y asegura que los datos queden guardados 
    return true;
}
//verificados de si se repite 
bool existeIdEnJson(json jArray, string id) {
    for (auto& item : jArray) { //recorre todos los item dentro de jarray 
        if (item.contains("idSol") && item["idSol"] == id) { //verifica que tenga la idsol para evitar errores (como qeu alguno estviera incompleto)
            return true;              //arriba= compara el id guardado con el id que se acaba de escribir 
        }
    }
    return false;
}

// validacion de lectura y registro de solicitud 


//funcion filtro (while) que se usa en cada pregunta del formulario (paso de parametros)
//prompt texto que aparece en la consola, mensaje error = mensaje que aparce si hay algo escrito mal en la consola
string leerCampoValidado(string prompt, string mensajeError, bool (*validador)(string)) {
    string entrada;
    while (true) {
        cout << prompt;
        getline(cin >> ws, entrada);

        if (validador(entrada)) {
            return entrada;
        }
        cout << "error: " << mensajeError << endl;
    }
}


//coordinacio de un pedido nuevo
void registrarSolicitud(string rutaArchivo) {
    cout << "\niwiwiwiwiwiw registro de solicitud de impresion 3d owowowowwo\n";

    json jArray = cargarJArray(rutaArchivo); //lee el solicitudes json y trae todos los pedidos para no borrarlos luego

    string id; //validacion doble del id 
    while (true) {
        id = leerCampoValidado( //llama a leercampovalidado
            "id de solicitud (4-12 caracteres, letras, numeros o _)",
            "id no valido, debe tener entre 4 y 12 caracteres ",
            validarIdSol
        );
        if (existeIdEnJson(jArray, id)) {
            cout << "ese id ya esta registrado, intenta con otro \n";
        }
        else {
            break;
        }
    }

    string nombres = leerCampoValidado(
        "nombres del client ",
        "nombre no valido ",
        validarTexto
    );

    string apellidos = leerCampoValidado(
        "apellidos del cliente: ",
        "apellido no valido ",
        validarTexto
    );

    string correo = leerCampoValidado(
        "correo electronico ",
        "correo no valido (ejemplo: cliente@dominio.com).",
        validarCorreo
    );

    string pieza = leerCampoValidado(
        "nombre de la pieza o archivo (ej. engranaje_20t.stl): ",
        "nombre de pieza no valido ",
        validarPieza
    );

    string material = leerCampoValidado(
        "material (PLA, ABS, PETG, TPU o Resina): ",
        "material no valido, escribe exactamente PLA, ABS, PETG, TPU o Resina.",
        validarMaterial
    );

    string color = leerCampoValidado(
        "color de la pieza: ",
        "color no valido (usa entre 2 y 50 letras, espacios o guiones).",
        validarTexto
    );

    string relleno = leerCampoValidado(
        "porcentaje de relleno (0 a 100): ",
        "relleno no valido, ingresa un numero entero entre 0 y 100.",
        validarRelleno
    );

    string cantidad = leerCampoValidado(
        "cantidad de piezas (1 a 999): ",
        "cantidad no valida, ingresa un numero entero entre 1 y 999.",
        validarCantidad
    );

    // creamos el objeto con los datos capturados
    solicitudImpresion nuevaSolicitud(id, nombres, apellidos, correo, pieza, material, color, relleno, cantidad);

    // pasamos los datos al objeto json usando los getters y lo agregamos al arreglo
    json jSolicitud;
    jSolicitud["idSol"] = nuevaSolicitud.getIdSol();
    jSolicitud["nomCli"] = nuevaSolicitud.getNomCli();
    jSolicitud["apeCli"] = nuevaSolicitud.getApeCli();
    jSolicitud["correoCli"] = nuevaSolicitud.getCorreoCli();
    jSolicitud["nomPieza"] = nuevaSolicitud.getNomPieza();
    jSolicitud["material"] = nuevaSolicitud.getMaterial();
    jSolicitud["color"] = nuevaSolicitud.getColor();
    jSolicitud["relleno"] = nuevaSolicitud.getRelleno();    

    jSolicitud["cantidad"] = nuevaSolicitud.getCantidad();

    jArray.push_back(jSolicitud);

    if (guardarJArray(rutaArchivo, jArray)) {
        cout << "\nsolicitud registrada y guardada en '" << rutaArchivo << "'.\n";
    }
}


int main() {
    cout << "\n SISTEMA DE PEDIDOS - IMPRESION 3D ";

    string rutaArchivo = "solicitudes.json";
    char opcion = 's';

    while (opcion == 's' || opcion == 'S') {
        registrarSolicitud(rutaArchivo);

        cout << "\ndesea registrar otra solicitud? (s/n): ";
        cin >> opcion;
        cin.ignore(10000, '\n');
    }

    cout << "\nsaliendo del programa\n";
    return 0;
}