#include <iostream>
#include <string>
using namespace std;

// Clase Libro: representa un libro con título, autor, año y si está disponible o no
class Libro {
private:
    string titulo;
    string autor;
    int anioPublicacion;
    bool disponible;

public:
    // Constructor: inicializa el libro con los datos que ingresa el usuario
    Libro(string t, string a, int anio) {
        titulo = t;
        autor = a;
        anioPublicacion = anio;
        disponible = true; // al inicio todos los libros están disponibles
    }

    // Muestra la información del libro en pantalla
    void mostrarInformacion() {
        cout << "Titulo: " << titulo << endl;
        cout << "Autor: " << autor << endl;
        cout << "Anio: " << anioPublicacion << endl;
        cout << "Disponible: " << (disponible ? "Si" : "No") << endl;
        cout << "-----------------------------" << endl;
    }

    // Cambia el estado del libro a reservado
    void marcarComoReservado() { disponible = false; }

    // Cambia el estado del libro a disponible
    void marcarComoDisponible() { disponible = true; }

    // Devuelve true si el libro está libre
    bool estaDisponible() { return disponible; }

    // Devuelve el título del libro
    string getTitulo() { return titulo; }
};

// Clase Usuario: representa a una persona que puede reservar libros
class Usuario {
private:
    string nombreUsuario;
    int idUsuario;

public:
    // Constructor: inicializa el usuario con nombre e ID
    Usuario(string nombre, int id) {
        nombreUsuario = nombre;
        idUsuario = id;
    }

    // Muestra la información del usuario
    void mostrarInformacion() {
        cout << "Usuario: " << nombreUsuario << " | ID: " << idUsuario << endl;
    }

    // Devuelve el ID del usuario
    int getIdUsuario() { return idUsuario; }

    // Devuelve el nombre del usuario
    string getNombreUsuario() { return nombreUsuario; }
};

// Clase Reserva: une un libro con un usuario y guarda la fecha de la reserva
class Reserva {
private:
    int idReserva;
    Libro* libroReservado;
    Usuario* usuarioQueReserva;
    string fechaReserva;

public:
    // Constructor: crea una reserva con los datos dados
    Reserva(int id, Libro* libro, Usuario* usuario, string fecha) {
        idReserva = id;
        libroReservado = libro;
        usuarioQueReserva = usuario;
        fechaReserva = fecha;
    }

    // Muestra los detalles de la reserva
    void mostrarDetallesReserva() {
        cout << "ID Reserva: " << idReserva << endl;
        cout << "Fecha: " << fechaReserva << endl;
        cout << "Libro reservado:" << endl;
        libroReservado->mostrarInformacion();
        cout << "Usuario que reserva:" << endl;
        usuarioQueReserva->mostrarInformacion();
        cout << "=============================" << endl;
    }
};

// Programa principal
int main() {
    // Aquí pedimos al usuario que ingrese los datos de los libros
    string titulo1, autor1, titulo2, autor2;
    int anio1, anio2;

    cout << "Ingrese datos del primer libro:\n";
    cout << "Titulo: "; getline(cin, titulo1);
    cout << "Autor: "; getline(cin, autor1);
    cout << "Anio: "; cin >> anio1;
    cin.ignore();

    cout << "\nIngrese datos del segundo libro:\n";
    cout << "Titulo: "; getline(cin, titulo2);
    cout << "Autor: "; getline(cin, autor2);
    cout << "Anio: "; cin >> anio2;
    cin.ignore();

    // Creamos los objetos Libro con los datos ingresados
    Libro libro1(titulo1, autor1, anio1);
    Libro libro2(titulo2, autor2, anio2);

    // Ahora pedimos los datos de los usuarios
    string nombreU1, nombreU2;
    int idU1, idU2;

    cout << "\nIngrese datos del primer usuario:\n";
    cout << "Nombre: "; getline(cin, nombreU1);
    cout << "ID: "; cin >> idU1;
    cin.ignore();

    cout << "\nIngrese datos del segundo usuario:\n";
    cout << "Nombre: "; getline(cin, nombreU2);
    cout << "ID: "; cin >> idU2;
    cin.ignore();

    // Creamos los objetos Usuario
    Usuario usuario1(nombreU1, idU1);
    Usuario usuario2(nombreU2, idU2);

    int contadorReservas = 0; // sirve para dar un número único a cada reserva

    // Mostramos el estado inicial de los libros
    cout << "\nEstado inicial de los libros:\n";
    libro1.mostrarInformacion();
    libro2.mostrarInformacion();

    // Aquí empieza la parte de reservar un libro
    cout << "Ingrese el titulo del libro a reservar: ";
    string tituloReserva;
    getline(cin, tituloReserva);

    cout << "Ingrese el ID del usuario que reserva: ";
    int idUsuario;
    cin >> idUsuario;
    cin.ignore();

    // Buscamos si el libro y el usuario existen
    Libro* libroSeleccionado = nullptr;
    if (tituloReserva == libro1.getTitulo()) libroSeleccionado = &libro1;
    else if (tituloReserva == libro2.getTitulo()) libroSeleccionado = &libro2;

    Usuario* usuarioSeleccionado = nullptr;
    if (idUsuario == usuario1.getIdUsuario()) usuarioSeleccionado = &usuario1;
    else if (idUsuario == usuario2.getIdUsuario()) usuarioSeleccionado = &usuario2;

    // Si todo es válido, se hace la reserva
    if (libroSeleccionado != nullptr && usuarioSeleccionado != nullptr) {
        if (libroSeleccionado->estaDisponible()) {
            contadorReservas++;
            libroSeleccionado->marcarComoReservado();
            Reserva nuevaReserva(contadorReservas, libroSeleccionado, usuarioSeleccionado, "23-07-2025");
            cout << "\nReserva realizada exitosamente:\n";
            nuevaReserva.mostrarDetallesReserva();
        } else {
            cout << "El libro no esta disponible.\n";
        }
    } else {
        cout << "Datos invalidos.\n";
    }

    // Parte de devolución de libros
    cout << "\nIngrese el titulo del libro a devolver: ";
    string tituloDevolver;
    getline(cin, tituloDevolver);

    if (tituloDevolver == libro1.getTitulo()) libro1.marcarComoDisponible();
    else if (tituloDevolver == libro2.getTitulo()) libro2.marcarComoDisponible();

    cout << "El libro ha sido liberado.\n";

    // Estado final de los libros después de la devolución
    cout << "\nEstado actual de los libros:\n";
    libro1.mostrarInformacion();
    libro2.mostrarInformacion();

    return 0;
}

