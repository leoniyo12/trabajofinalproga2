#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <cctype>
#include <iomanip>
#include "nlohmann/json.hpp"

using namespace std;
using json = nlohmann::json;

class Usuario {
private:
    string idUsr;
    string nomUsr;
    string apeUsr;
    string passwdUsr;
    string correoUsr;

public:
    Usuario() {
        idUsr = "Sin datos";
        nomUsr = "Sin datos";
        apeUsr = "Sin datos";
        passwdUsr = "Sin datos";
        correoUsr = "Sin datos";
    }

    Usuario(string id, string nombres, string apellidos, string contrasena, string correo) {
        idUsr = id;
        nomUsr = nombres;
        apeUsr = apellidos;
        passwdUsr = contrasena;
        correoUsr = correo;
    }

    string getIdUsr() { return idUsr; }
    string getNomUsr() { return nomUsr; }
    string getApeUsr() { return apeUsr; }
    string getPasswdUsr() { return passwdUsr; }
    string getCorreoUsr() { return correoUsr; }
};

class Figura3D {
private:
    string idFig;
    string nomFig;
    string catFig;
    double precioFig;

public:
    Figura3D() {
        idFig = "Sin datos";
        nomFig = "Sin datos";
        catFig = "Sin datos";
        precioFig = 0.0;
    }

    Figura3D(string id, string nombre, string categoria, double precio) {
        idFig = id;
        nomFig = nombre;
        catFig = categoria;
        precioFig = precio;
    }

    string getIdFig() { return idFig; }
    string getNomFig() { return nomFig; }
    string getCatFig() { return catFig; }
    double getPrecioFig() { return precioFig; }
};

class solicitudImpresion {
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
    solicitudImpresion() {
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

bool validarIdUsr(string id) {
    regex patronId(R"(^[A-Za-z0-9_]{4,12}$)");
    return regex_match(id, patronId);
}

bool validarIdFig(string id) {
    regex patronId(R"(^[A-Za-z0-9_-]{3,15}$)");
    return regex_match(id, patronId);
}

//mayusculas, minisculas, numeros 0 al 9 y guiones bajos, rechaza tildes y simbolos como el - y # *------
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

bool validarPasswd(string password) {
    regex patronLongitud(R"(^\S{8,64}$)");
    if (!regex_match(password, patronLongitud)) {
        return false;
    }

    bool tieneMayuscula = false;
    bool tieneMinuscula = false;
    bool tieneDigito = false;

    for (unsigned char c : password) {
        if (isupper(c)) tieneMayuscula = true;
        else if (islower(c)) tieneMinuscula = true;
        else if (isdigit(c)) tieneDigito = true;
    }

    return tieneMayuscula && tieneMinuscula && tieneDigito;
}

bool validarPrecio(string precio) {
    regex patronPrecio(R"(^[1-9][0-9]*(?:\.[0-9]{1,2})?$)");
    return regex_match(precio, patronPrecio);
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
        cerr << "No se pudo abrir el archivo " << rutaArchivo << "\n";
        return false; //si no devuelve false 
    }

    archivo << jArray.dump(4); //espacios para que sea legible 
    archivo.close(); //ciera el archivo y asegura que los datos queden guardados 
    return true;
}

bool existeIdUsrEnJson(json jArray, string id) {
    for (auto& item : jArray) {
        if (item.contains("idUsr") && item["idUsr"] == id) {
            return true;
        }
    }
    return false;
}

bool existeCorreoEnJson(json jArray, string correo) {
    for (auto& item : jArray) {
        if (item.contains("correoUsr") && item["correoUsr"] == correo) {
            return true;
        }
    }
    return false;
}

bool existeIdFigEnJson(json jArray, string id) {
    for (auto& item : jArray) {
        if (item.contains("idFig") && item["idFig"] == id) {
            return true;
        }
    }
    return false;
}

//verificados de si se repite 
bool existeIdSolEnJson(json jArray, string id) {
    for (auto& item : jArray) { //recorre todos los item dentro de jarray 
        if (item.contains("idSol") && item["idSol"] == id) { //verifica que tenga la idsol para evitar errores (como qeu alguno estviera incompleto)
            return true; //arriba= compara el id guardado con el id que se acaba de escribir 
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
        cout << "Error: " << mensajeError << endl;
    }
}

void signUp(string rutaUsuarios) {
    cout << "\n* * * SIGN UP DE USUARIO * * *\n";

    json jArray = cargarJArray(rutaUsuarios);

    string id;
    while (true) {
        id = leerCampoValidado(
            "ID Usuario (4-12 caracteres, letras/numeros/_): ",
            "ID NO valido. Debe tener entre 4 y 12 caracteres alfanumericos o '_'",
            validarIdUsr
        );
        if (existeIdUsrEnJson(jArray, id)) {
            cout << "Ese idUsuario ya esta registrado.\n";
        }
        else {
            break;
        }
    }

    string nombres = leerCampoValidado(
        "Nombres: ",
        "Nombre no valido (2-50 letras, espacios o guiones).",
        validarTexto
    );

    string apellidos = leerCampoValidado(
        "Apellidos: ",
        "Apellido no valido (2-50 letras, espacios o guiones).",
        validarTexto
    );

    string correo;
    while (true) {
        correo = leerCampoValidado(
            "Correo electronico: ",
            "Correo no valido (ej. usuario@dominio.com).",
            validarCorreo
        );
        if (existeCorreoEnJson(jArray, correo)) {
            cout << "Ese correoUsuario ya esta registrado.\n";
        }
        else {
            break;
        }
    }

    string contrasena = leerCampoValidado(
        "Contrasena (min. 8 caracteres, 1 mayuscula, 1 minuscula, 1 numero): ",
        "Contrasena invalida. Minimo 8 caracteres sin espacios, 1 mayuscula, 1 minuscula y 1 numero.",
        validarPasswd
    );

    Usuario nuevoUsuario(id, nombres, apellidos, contrasena, correo);

    json jUsuario;
    jUsuario["idUsr"] = nuevoUsuario.getIdUsr();
    jUsuario["nomUsr"] = nuevoUsuario.getNomUsr();
    jUsuario["apeUsr"] = nuevoUsuario.getApeUsr();
    jUsuario["passwdUsr"] = nuevoUsuario.getPasswdUsr();
    jUsuario["correoUsr"] = nuevoUsuario.getCorreoUsr();

    jArray.push_back(jUsuario);

    if (guardarJArray(rutaUsuarios, jArray)) {
        cout << "\nUsuario registrado y guardado en '" << rutaUsuarios << "'.\n";
    }
}

bool login(string rutaUsuarios, Usuario& usuarioActivo) {
    cout << "\n* * * LOGIN DE USUARIO * * *\n";

    json jArray = cargarJArray(rutaUsuarios);
    if (jArray.empty()) {
        cout << "No hay usuarios registrados.\n";
        return false;
    }

    string idOCorreo, contrasena;
    cout << "ID Usuario o Correo electronico: ";
    getline(cin >> ws, idOCorreo);
    cout << "Contrasena: ";
    getline(cin >> ws, contrasena);

    for (auto& item : jArray) {
        if (item.contains("idUsr") && item.contains("correoUsr") && item.contains("passwdUsr")) {
            bool coincide = (item["idUsr"] == idOCorreo || item["correoUsr"] == idOCorreo);
            if (coincide && item["passwdUsr"] == contrasena) {
                usuarioActivo = Usuario(
                    item["idUsr"].get<string>(),
                    item["nomUsr"].get<string>(),
                    item["apeUsr"].get<string>(),
                    item["passwdUsr"].get<string>(),
                    item["correoUsr"].get<string>()
                );
                cout << "\nBienvenido, " << usuarioActivo.getNomUsr() << " " << usuarioActivo.getApeUsr() << ".\n";
                return true;
            }
        }
    }

    cout << "\nID Usuario, correo o contrasena incorrectos.\n";
    return false;
}

void publicarFigura(string rutaFiguras) {
    cout << "\n* * * PUBLICAR / AGREGAR FIGURA 3D * * *\n";

    json jArray = cargarJArray(rutaFiguras);

    string id;
    while (true) {
        id = leerCampoValidado(
            "ID Figura (3-15 caracteres, letras/numeros/_/-): ",
            "ID NO valido. Debe tener entre 3 y 15 caracteres alfanumericos, '_' o '-'.",
            validarIdFig
        );
        if (existeIdFigEnJson(jArray, id)) {
            cout << "Ese idFigura ya existe en el catalogo.\n";
        }
        else {
            break;
        }
    }

    string nombre = leerCampoValidado(
        "Nombre de la figura: ",
        "Nombre no valido (2-50 caracteres).",
        validarPieza
    );

    string categoria = leerCampoValidado(
        "Categoria (ej. Blender, Escultura, Personajes, etc.): ",
        "Categoria no valida (2-50 letras, espacios o guiones).",
        validarTexto
    );

    string precioStr = leerCampoValidado(
        "Precio de venta en linea: ",
        "Precio no valido. Ingrese un numero positivo.",
        validarPrecio
    );

    double precio = stod(precioStr);
    Figura3D nuevaFigura(id, nombre, categoria, precio);

    json jFigura;
    jFigura["idFig"] = nuevaFigura.getIdFig();
    jFigura["nomFig"] = nuevaFigura.getNomFig();
    jFigura["catFig"] = nuevaFigura.getCatFig();
    jFigura["precioFig"] = nuevaFigura.getPrecioFig();

    jArray.push_back(jFigura);

    if (guardarJArray(rutaFiguras, jArray)) {
        cout << "\nFigura publicada y guardada en '" << rutaFiguras << "'.\n";
    }
}

void verCatalogoFiguras(string rutaFiguras) {
    cout << "\n* * * CATALOGO DE FIGURAS 3D * * *\n";

    json jArray = cargarJArray(rutaFiguras);
    if (jArray.empty()) {
        cout << "No hay figuras registradas en el catalogo.\n";
        return;
    }

    cout << fixed << setprecision(2);
    int indice = 1;
    for (auto& item : jArray) {
        cout << indice << ". [" << item["idFig"].get<string>() << "] "
             << item["nomFig"].get<string>()
             << " | Categoria: " << item["catFig"].get<string>()
             << " | Precio: $" << item["precioFig"].get<double>() << "\n";
        indice++;
    }
}

void comprarVenderFigura(string rutaFiguras, string rutaVentas, Usuario& usuarioActivo) {
    cout << "\n* * * VENTA / COMPRA DE FIGURA 3D * * *\n";

    json jFiguras = cargarJArray(rutaFiguras);
    if (jFiguras.empty()) {
        cout << "No hay figuras disponibles en el catalogo.\n";
        return;
    }

    verCatalogoFiguras(rutaFiguras);

    string idSeleccionado;
    cout << "\nIngrese ID Figura a comprar/vender: ";
    getline(cin >> ws, idSeleccionado);

    for (auto& item : jFiguras) {
        if (item.contains("idFig") && item["idFig"] == idSeleccionado) {
            json jVentas = cargarJArray(rutaVentas);

            json jVenta;
            jVenta["idUsr"] = usuarioActivo.getIdUsr();
            jVenta["nomUsr"] = usuarioActivo.getNomUsr();
            jVenta["idFig"] = item["idFig"];
            jVenta["nomFig"] = item["nomFig"];
            jVenta["catFig"] = item["catFig"];
            jVenta["precioFig"] = item["precioFig"];

            jVentas.push_back(jVenta);

            if (guardarJArray(rutaVentas, jVentas)) {
                cout << "\nVenta registrada y guardada en '" << rutaVentas << "'.\n";
            }
            return;
        }
    }

    cout << "No se encontro ese idFigura en el catalogo.\n";
}

void verHistorialVentas(string rutaVentas) {
    cout << "\n* * * HISTORIAL DE VENTAS * * *\n";

    json jVentas = cargarJArray(rutaVentas);
    if (jVentas.empty()) {
        cout << "No hay ventas registradas.\n";
        return;
    }

    cout << fixed << setprecision(2);
    int indice = 1;
    for (auto& item : jVentas) {
        cout << indice << ". Usuario: " << item["nomUsr"].get<string>()
             << " (" << item["idUsr"].get<string>() << ")"
             << " | [" << item["idFig"].get<string>() << "] " << item["nomFig"].get<string>()
             << " | Precio: $" << item["precioFig"].get<double>() << "\n";
        indice++;
    }
}

void menuVentasFiguras(string rutaFiguras, string rutaVentas, Usuario& usuarioActivo) {
    string opcion;
    while (true) {
        cout << "\n* * * TIENDA / VENTAS FIGURAS 3D * * *\n";
        cout << "Usuario activo: " << usuarioActivo.getNomUsr() << " (" << usuarioActivo.getIdUsr() << ")\n";
        cout << "1. Publicar / Agregar figura\n";
        cout << "2. Ver catalogo\n";
        cout << "3. Comprar / Vender figura\n";
        cout << "4. Ver historial de ventas\n";
        cout << "5. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";
        getline(cin >> ws, opcion);

        if (opcion == "1") {
            publicarFigura(rutaFiguras);
        }
        else if (opcion == "2") {
            verCatalogoFiguras(rutaFiguras);
        }
        else if (opcion == "3") {
            comprarVenderFigura(rutaFiguras, rutaVentas, usuarioActivo);
        }
        else if (opcion == "4") {
            verHistorialVentas(rutaVentas);
        }
        else if (opcion == "5") {
            break;
        }
        else {
            cout << "Opcion no valida.\n";
        }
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
        if (existeIdSolEnJson(jArray, id)) {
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

void verSolicitudesImpresion(string rutaSolicitudes) {
    cout << "\n SISTEMA DE PEDIDOS - IMPRESION 3D \n";

    json jArray = cargarJArray(rutaSolicitudes);
    if (jArray.empty()) {
        cout << "no hay solicitudes registradas\n";
        return;
    }

    int indice = 1;
    for (auto& item : jArray) {
        cout << indice << ". [" << item["idSol"].get<string>() << "] "
             << item["nomPieza"].get<string>()
             << " | cliente: " << item["nomCli"].get<string>() << " " << item["apeCli"].get<string>()
             << " | material: " << item["material"].get<string>()
             << " (" << item["color"].get<string>() << ", " << item["relleno"].get<string>() << "%)"
             << " | cant: " << item["cantidad"].get<string>() << "\n";
        indice++;
    }
}

void menuSolicitudesImpresion(string rutaSolicitudes, Usuario& usuarioActivo) {
    string opcion;
    while (true) {
        cout << "\n SISTEMA DE PEDIDOS - IMPRESION 3D \n";
        cout << "Usuario activo: " << usuarioActivo.getNomUsr() << " (" << usuarioActivo.getIdUsr() << ")\n";
        cout << "1. registrar nueva solicitud\n";
        cout << "2. ver solicitudes registradas\n";
        cout << "3. volver al menu principal\n";
        cout << "Seleccione una opcion: ";
        getline(cin >> ws, opcion);

        if (opcion == "1") {
            registrarSolicitud(rutaSolicitudes);
        }
        else if (opcion == "2") {
            verSolicitudesImpresion(rutaSolicitudes);
        }
        else if (opcion == "3") {
            break;
        }
        else {
            cout << "opcion no valida\n";
        }
    }
}

int main() {
    string rutaUsuarios = "usuarios.json";
    string rutaFiguras = "figuras3d.json";
    string rutaVentas = "ventas.json";
    string rutaSolicitudes = "solicitudes.json";

    Usuario usuarioActivo;
    bool sesionIniciada = false;
    string opcion;

    while (true) {
        cout << "\n* * * MENU PRINCIPAL * * *\n";
        if (sesionIniciada) {
            cout << "Sesion iniciada: " << usuarioActivo.getNomUsr() << " " << usuarioActivo.getApeUsr() << "\n";
        }
        cout << "1. Sign Up\n";
        cout << "2. Login\n";
        cout << "3. Menu Ventas Figuras 3D\n";
        cout << "4. Menu Solicitudes Impresion 3D\n";
        cout << "5. Salir\n";
        cout << "Seleccione una opcion: ";
        getline(cin >> ws, opcion);

        if (opcion == "1") {
            signUp(rutaUsuarios);
        }
        else if (opcion == "2") {
            if (login(rutaUsuarios, usuarioActivo)) {
                sesionIniciada = true;
            }
        }
        else if (opcion == "3") {
            if (!sesionIniciada) {
                cout << "Debe iniciar sesion primero.\n";
            }
            else {
                menuVentasFiguras(rutaFiguras, rutaVentas, usuarioActivo);
            }
        }
        else if (opcion == "4") {
            if (!sesionIniciada) {
                cout << "Debe iniciar sesion primero.\n";
            }
            else {
                menuSolicitudesImpresion(rutaSolicitudes, usuarioActivo);
            }
        }
        else if (opcion == "5") {
            cout << "\nsaliendo del programa\n";
            break;
        }
        else {
            cout << "Opcion no valida.\n";
        }
    }

    return 0;
}