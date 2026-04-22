#include <iostream>
#include <string>
using namespace std;

// Clase Libro
class Libro {
private:
    string titulo;
    string autor;
    int anioPublicacion;
    bool disponible;

public:
    Libro(string t, string a, int anio) {
        titulo = t;
        autor = a;
        anioPublicacion = anio;
        disponible = true; // inicialmente disponible
    }

    void mostrarInformacion() {
        cout << "Titulo: " << titulo << endl;
        cout << "Autor: " << autor << endl;
        cout << "Anio: " << anioPublicacion << endl;
        cout << "Disponible: " << (disponible ? "Si" : "No") << endl;
        cout << "-----------------------------" << endl;
    }

    void marcarComoReservado() { disponible = false; }
    void marcarComoDisponible() { disponible = true; }

    bool estaDisponible() { return disponible; }
    string getTitulo() { return titulo; }
};

// Clase Usuario
class Usuario {
private:
    string nombreUsuario;
    int idUsuario;

public:
    Usuario(string nombre, int id) {
        nombreUsuario = nombre;
        idUsuario = id;
    }

    void mostrarInformacion() {
        cout << "Usuario: " << nombreUsuario << " | ID: " << idUsuario << endl;
    }

    int getIdUsuario() { return idUsuario; }
    string getNombreUsuario() { return nombreUsuario; }
};

// Clase Reserva
class Reserva {
private:
    int idReserva;
    Libro* libroReservado;
    Usuario* usuarioQueReserva;
    string fechaReserva;

public:
    Reserva(int id, Libro* libro, Usuario* usuario, string fecha) {
        idReserva = id;
        libroReservado = libro;
        usuarioQueReserva = usuario;
        fechaReserva = fecha;
    }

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
    // Inicializacion con otros libros
    Libro libro1("La Metamorfosis", "Franz Kafka", 1915);
    Libro libro2("Orgullo y Prejuicio", "Jane Austen", 1813);

    Usuario usuario1("Luis Herrera", 1);
    Usuario usuario2("Maria Lopez", 2);

    int contadorReservas = 0;

    // Mostrar estado inicial
    cout << "Estado inicial de los libros:" << endl;
    libro1.mostrarInformacion();
    libro2.mostrarInformacion();

    // Funcionalidad de reserva
    cout << "Ingrese el titulo del libro a reservar: ";
    string tituloReserva;
    getline(cin, tituloReserva);

    cout << "Ingrese el ID del usuario que reserva: ";
    int idUsuario;
    cin >> idUsuario;
    cin.ignore();

    Libro* libroSeleccionado = nullptr;
    if (tituloReserva == libro1.getTitulo()) libroSeleccionado = &libro1;
    else if (tituloReserva == libro2.getTitulo()) libroSeleccionado = &libro2;

    Usuario* usuarioSeleccionado = nullptr;
    if (idUsuario == usuario1.getIdUsuario()) usuarioSeleccionado = &usuario1;
    else if (idUsuario == usuario2.getIdUsuario()) usuarioSeleccionado = &usuario2;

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

    // Cancelacion/Devolucion
    cout << "\nIngrese el titulo del libro a devolver: ";
    string tituloDevolver;
    getline(cin, tituloDevolver);

    if (tituloDevolver == libro1.getTitulo()) libro1.marcarComoDisponible();
    else if (tituloDevolver == libro2.getTitulo()) libro2.marcarComoDisponible();

    cout << "El libro ha sido liberado.\n";

    // Estado final
    cout << "\nEstado actual de los libros:\n";
    libro1.mostrarInformacion();
    libro2.mostrarInformacion();

    return 0;
}

}

