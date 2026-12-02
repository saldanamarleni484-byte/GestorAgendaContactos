#include <iostream>
#include <string>
#include <limits>
using namespace std;
struct Contacto
{
    string nombre;
    string telefono;
    string correo;
};
struct Nodo {
    string nombre;
    Nodo* siguiente;
};
// Estructura para la pila de historial
struct NodoPila {
    string operacion;
    NodoPila* siguiente;
};

NodoPila* cima = nullptr;

// Estructura para la cola de contactos pendientes
struct NodoCola {
    string nombre;
    string telefono;
    string correo;
    NodoCola* siguiente;
};

NodoCola* frente = nullptr;
NodoCola* finalCola = nullptr;

// Estructura para el arbol binario de busqueda
struct NodoArbol {
    string nombre;
    NodoArbol* izquierdo;
    NodoArbol* derecho;
};

NodoArbol* raiz = nullptr;

// Arreglo dinamico de contactos
Contacto* contactos = nullptr;

int cantidad = 0;
int capacidad = 0;

Nodo* cabeza = nullptr;
void agregarAListaEnlazada(string nombre);
void agregarHistorial(string operacion);
void agregarACola(string nombre, string telefono, string correo);
void transferirContactosPendientes();
void agregarContactoPendiente();
void mostrarCola();
void eliminarDeCola();
void eliminarDeColaPorNombre(string nombre);
void eliminarDelArbol(NodoArbol*& nodo, string nombre);
void modificarContacto();
void buscarPorTelefono();
void insertarArbol(string nombre);
void mostrarPreorden(NodoArbol* nodo);
void mostrarInorden(NodoArbol* nodo);

void aumentarCapacidad()
{
    capacidad = (capacidad == 0) ? 2 : capacidad * 2;

    Contacto* nuevo = new Contacto[capacidad];

    for (int i = 0; i < cantidad; i++)
    {
        nuevo[i] = contactos[i];
    }

    delete[] contactos;

    contactos = nuevo;
}
void agregarContacto()
{
    if (cantidad == capacidad)
    {
        aumentarCapacidad();
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n--- AGREGAR CONTACTO ---\n";

    do
    {
        cout << "Ingrese el nombre: ";
        getline(cin, contactos[cantidad].nombre);

        if (contactos[cantidad].nombre.empty())
        {
            cout << "Error: el nombre no puede estar vacio.\n";
        }

    } while (contactos[cantidad].nombre.empty());
    do
    {
        cout << "Ingrese el telefono: ";
        getline(cin, contactos[cantidad].telefono);

        if (contactos[cantidad].telefono.empty())
        {
            cout << "Error: el telefono no puede estar vacio.\n";
        }

    } while (contactos[cantidad].telefono.empty());

    do
    {
        cout << "Ingrese el correo electronico: ";
        getline(cin, contactos[cantidad].correo);

        if (contactos[cantidad].correo.empty() ||
            contactos[cantidad].correo.find('@') == string::npos)
        {
            cout << "Error: ingrese un correo valido.\n";
        }

    } while (contactos[cantidad].correo.empty() ||
        contactos[cantidad].correo.find('@') == string::npos);
    cantidad++;
    agregarAListaEnlazada(contactos[cantidad - 1].nombre);
    agregarHistorial("Se registro un contacto: " + contactos[cantidad - 1].nombre);
   
    
    insertarArbol(contactos[cantidad - 1].nombre);

    cout << "\nContacto agregado correctamente.\n";
}
void agregarContactoPendiente()
{
    string nombre, telefono, correo;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n--- AGREGAR CONTACTO PENDIENTE ---\n";

    cout << "Ingrese el nombre: ";
    getline(cin, nombre);

    cout << "Ingrese el telefono: ";
    getline(cin, telefono);

    cout << "Ingrese el correo: ";
    getline(cin, correo);

    agregarACola(nombre, telefono, correo);

    cout << "Contacto agregado a la cola de pendientes.\n";
}

void mostrarContactos()
{
    cout << "\n--- LISTA DE CONTACTOS ---\n";

    if (cantidad == 0)
    {
        cout << "No hay contactos registrados.\n";
        return;
    }

    for (int i = 0; i < cantidad; i++)
    {
        cout << "\nContacto #" << i + 1 << endl;
        cout << "Nombre: " << contactos[i].nombre << endl;
        cout << "Telefono: " << contactos[i].telefono << endl;
        cout << "Correo: " << contactos[i].correo << endl;
    }

    cout << "\nTotal de contactos: " << cantidad << endl;
}

void buscarContacto()
{
    string nombreBuscar;
    bool encontrado = false;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n--- BUSCAR CONTACTO ---\n";
    cout << "Ingrese el nombre que desea buscar: ";
    getline(cin, nombreBuscar);

    for (int i = 0; i < cantidad; i++)
    {
        if (contactos[i].nombre == nombreBuscar)
        {
            cout << "\nContacto encontrado:\n";
            cout << "Nombre: " << contactos[i].nombre << endl;
            cout << "Telefono: " << contactos[i].telefono << endl;
            cout << "Correo: " << contactos[i].correo << endl;

            encontrado = true;
            break;
        }
    }
    

    if (!encontrado)
    {
        cout << "\nNo se encontro el contacto.\n";
    }
}
void buscarPorTelefono()
{
    if (cantidad == 0)
    {
        cout << "No hay contactos registrados.\n";
        return;
    }

    string telefonoBuscar;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Ingrese el telefono que desea buscar: ";
    getline(cin, telefonoBuscar);

    bool encontrado = false;

    for (int i = 0; i < cantidad; i++)
    {
        if (contactos[i].telefono == telefonoBuscar)
        {
            cout << "\nContacto encontrado:\n";
            cout << "Nombre: " << contactos[i].nombre << endl;
            cout << "Telefono: " << contactos[i].telefono << endl;
            cout << "Correo: " << contactos[i].correo << endl;

            encontrado = true;
            break;
        }
    }

    if (!encontrado)
    {
        cout << "No se encontro el contacto.\n";
    }
}
void ordenarContactos()
{
    for (int i = 0; i < cantidad - 1; i++)
    {
        for (int j = 0; j < cantidad - i - 1; j++)
        {
            if (contactos[j].nombre > contactos[j + 1].nombre)
            {
                Contacto temporal = contactos[j];
                contactos[j] = contactos[j + 1];
                contactos[j + 1] = temporal;
            }
        }
    }
}

void busquedaBinaria()
{
    if (cantidad == 0)
    {
        cout << "No hay contactos registrados.\n";
        return;
    }

    ordenarContactos();

    string nombreBuscar;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nIngrese el nombre que desea buscar: ";
    getline(cin, nombreBuscar);

    int inicio = 0;
    int fin = cantidad - 1;
    bool encontrado = false;

    while (inicio <= fin)
    {
        int medio = (inicio + fin) / 2;

        if (contactos[medio].nombre == nombreBuscar)
        {
            cout << "\nContacto encontrado:\n";
            cout << "Nombre: " << contactos[medio].nombre << endl;
            cout << "Telefono: " << contactos[medio].telefono << endl;
            cout << "Correo: " << contactos[medio].correo << endl;

            encontrado = true;
            break;
        }
        else if (contactos[medio].nombre < nombreBuscar)
        {
            inicio = medio + 1;
        }
        else
        {
            fin = medio - 1;
        }
    }

    if (!encontrado)
    {
        cout << "No se encontro el contacto.\n";
    }
}

void eliminarContacto()
{
    if (cantidad == 0)
    {
        cout << "No hay contactos para eliminar.\n";
        return;
    }

    string nombreEliminar;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Ingrese el nombre del contacto que desea eliminar: ";
    getline(cin, nombreEliminar);

    int posicion = -1;

    // Buscar en el arreglo dinamico
    for (int i = 0; i < cantidad; i++)
    {
        if (contactos[i].nombre == nombreEliminar)
        {
            posicion = i;
            break;
        }
    }

    if (posicion == -1)
    {
        cout << "Contacto no encontrado.\n";
        return;
    }

    // Eliminar de la lista enlazada
    Nodo* actual = cabeza;
    Nodo* anterior = nullptr;

    while (actual != nullptr)
    {
        if (actual->nombre == nombreEliminar)
        {
            if (anterior == nullptr)
            {
                cabeza = actual->siguiente;
            }
            else
            {
                anterior->siguiente = actual->siguiente;
            }

            delete actual;
            break;
        }

        anterior = actual;
        actual = actual->siguiente;
    }

    // Eliminar del arreglo dinamico
    for (int i = posicion; i < cantidad - 1; i++)
    {
        contactos[i] = contactos[i + 1];
    }

    cantidad--;
    eliminarDeColaPorNombre(nombreEliminar);
    eliminarDelArbol(raiz, nombreEliminar);
    cout << "Contacto eliminado correctamente.\n";
    agregarHistorial("Se elimino un contacto: " + nombreEliminar);
}

void modificarContacto()
{
    if (cantidad == 0)
    {
        cout << "No hay contactos para modificar.\n";
        return;
    }

    string nombreBuscar;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Ingrese el nombre del contacto que desea modificar: ";
    getline(cin, nombreBuscar);

    int posicion = -1;

    for (int i = 0; i < cantidad; i++)
    {
        if (contactos[i].nombre == nombreBuscar)
        {
            posicion = i;
            break;
        }
    }

    if (posicion == -1)
    {
        cout << "Contacto no encontrado.\n";
        return;
    }
    string nombreAnterior = contactos[posicion].nombre;
    cout << "Ingrese el nuevo nombre: ";
    getline(cin, contactos[posicion].nombre);

    cout << "Ingrese el nuevo telefono: ";
    getline(cin, contactos[posicion].telefono);

    cout << "Ingrese el nuevo correo: ";
    getline(cin, contactos[posicion].correo);

    agregarHistorial("Se modifico un contacto: " + contactos[posicion].nombre);
    Nodo* actual = cabeza;

    while (actual != nullptr)
    {
        if (actual->nombre == nombreAnterior)
        {
            actual->nombre = contactos[posicion].nombre;
            break;
        }

        actual = actual->siguiente;
    }
    NodoCola* actualCola = frente;

    while (actualCola != nullptr)
    {
        if (actualCola->nombre == nombreAnterior)
        {
            actualCola->nombre = contactos[posicion].nombre;
            break;
        }

        actualCola = actualCola->siguiente;
    }
    eliminarDelArbol(raiz, nombreAnterior);
    insertarArbol(contactos[posicion].nombre);

    cout << "Contacto modificado correctamente.\n";
}
void agregarAListaEnlazada(string nombre)
{
    Nodo* nuevo = new Nodo;

    nuevo->nombre = nombre;
    nuevo->siguiente = nullptr;

    if (cabeza == nullptr)
    {
        cabeza = nuevo;
    }
    else
    {
        Nodo* actual = cabeza;

        while (actual->siguiente != nullptr)
        {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo;
    }
}

void mostrarListaEnlazada()
{
    if (cabeza == nullptr)
    {
        cout << "La lista enlazada esta vacia.\n";
        return;
    }

    Nodo* actual = cabeza;

    cout << "\nCONTACTOS EN LA LISTA ENLAZADA\n";

    while (actual != nullptr)
    {
        cout << actual->nombre << endl;
        actual = actual->siguiente;
    }
}

void agregarHistorial(string operacion)
{
    NodoPila* nuevo = new NodoPila;

    nuevo->operacion = operacion;
    nuevo->siguiente = cima;

    cima = nuevo;
}

void mostrarHistorial()
{
    if (cima == nullptr)
    {
        cout << "No hay operaciones en el historial.\n";
        return;
    }

    NodoPila* actual = cima;

    cout << "\n--- HISTORIAL DE OPERACIONES ---\n";

    while (actual != nullptr)
    {
        cout << actual->operacion << endl;
        actual = actual->siguiente;
    }
}

void agregarACola(string nombre, string telefono, string correo)
{
    NodoCola* nuevo = new NodoCola;

    nuevo->nombre = nombre;
    nuevo->telefono = telefono;
    nuevo->correo = correo;
    nuevo->siguiente = nullptr;

    if (frente == nullptr)
    {
        frente = nuevo;
        finalCola = nuevo;
    }
    else
    {
        finalCola->siguiente = nuevo;
        finalCola = nuevo;
    }
}
void mostrarCola()
{
    if (frente == nullptr)
    {
        cout << "No hay contactos pendientes.\n";
        return;
    }

    NodoCola* actual = frente;

    cout << "\n--- CONTACTOS PENDIENTES ---\n";

    while (actual != nullptr)
    {
        cout << actual->nombre << endl;
        actual = actual->siguiente;
    }
}

void eliminarDeCola()
{
    if (frente == nullptr)
    {
        cout << "No hay contactos pendientes.\n";
        return;
    }

    NodoCola* temporal = frente;

    cout << "Contacto retirado de la cola: "
        << temporal->nombre << endl;

    frente = frente->siguiente;

    if (frente == nullptr)
    {
        finalCola = nullptr;
    }

    delete temporal;
}
void transferirContactosPendientes()
{
    if (frente == nullptr)
    {
        cout << "No hay contactos pendientes para transferir.\n";
        return;
    }

    while (frente != nullptr)
    {
        if (cantidad == capacidad)
        {
            aumentarCapacidad();
        }

        NodoCola* temporal = frente;

        contactos[cantidad].nombre = temporal->nombre;
        contactos[cantidad].telefono = temporal->telefono;
        contactos[cantidad].correo = temporal->correo;

        cantidad++;

        agregarAListaEnlazada(temporal->nombre);
        insertarArbol(temporal->nombre);

        agregarHistorial("Contacto transferido: " + temporal->nombre);

        frente = frente->siguiente;

        if (frente == nullptr)
        {
            finalCola = nullptr;
        }

        delete temporal;
    }

    cout << "Contactos transferidos correctamente.\n";
}
  
void eliminarDeColaPorNombre(string nombre)
{
    NodoCola* actual = frente;
    NodoCola* anterior = nullptr;

    while (actual != nullptr)
    {
        if (actual->nombre == nombre)
        {
            if (anterior == nullptr)
                frente = actual->siguiente;
            else
                anterior->siguiente = actual->siguiente;

            if (actual == finalCola)
                finalCola = anterior;

            delete actual;
            return;
        }

        anterior = actual;
        actual = actual->siguiente;
    }
}
void insertarArbol(string nombre)
{
    NodoArbol* nuevo = new NodoArbol;

    nuevo->nombre = nombre;
    nuevo->izquierdo = nullptr;
    nuevo->derecho = nullptr;

    if (raiz == nullptr)
    {
        raiz = nuevo;
        return;
    }

    NodoArbol* actual = raiz;
    NodoArbol* padre = nullptr;

    while (actual != nullptr)
    {
        padre = actual;

        if (nombre < actual->nombre)
        {
            actual = actual->izquierdo;
        }
        else
        {
            actual = actual->derecho;
        }
    }

    if (nombre < padre->nombre)
    {
        padre->izquierdo = nuevo;
    }
    else
    {
        padre->derecho = nuevo;
    }
}
void mostrarPreorden(NodoArbol* nodo)
{
    if (nodo == nullptr)
    {
        return;
    }

    cout << nodo->nombre << endl;

    mostrarPreorden(nodo->izquierdo);
    mostrarPreorden(nodo->derecho);
}
void mostrarInorden(NodoArbol* nodo)
{
    if (nodo == nullptr)
    {
        return;
    }

    mostrarInorden(nodo->izquierdo);

    cout << nodo->nombre << endl;

    mostrarInorden(nodo->derecho);
}
void eliminarDelArbol(NodoArbol*& nodo, string nombre)
{
    if (nodo == nullptr)
        return;

    if (nombre < nodo->nombre)
    {
        eliminarDelArbol(nodo->izquierdo, nombre);
    }
    else if (nombre > nodo->nombre)
    {
        eliminarDelArbol(nodo->derecho, nombre);
    }
    else
    {
        if (nodo->izquierdo == nullptr && nodo->derecho == nullptr)
        {
            delete nodo;
            nodo = nullptr;
        }
        else if (nodo->izquierdo == nullptr)
        {
            NodoArbol* temporal = nodo;
            nodo = nodo->derecho;
            delete temporal;
        }
        else if (nodo->derecho == nullptr)
        {
            NodoArbol* temporal = nodo;
            nodo = nodo->izquierdo;
            delete temporal;
        }
        else
        {
            NodoArbol* sucesor = nodo->derecho;

            while (sucesor->izquierdo != nullptr)
                sucesor = sucesor->izquierdo;

            nodo->nombre = sucesor->nombre;
            eliminarDelArbol(nodo->derecho, sucesor->nombre);
        }
    }
}

int main()
{
    int opcion;

    do
    {
        cout << "\n==================================" << endl;
        cout << "     GESTOR DE AGENDA CONTACTOS" << endl;
        cout << "==================================" << endl;
        cout << "1. Agregar contacto" << endl;
        cout << "2. Mostrar contactos" << endl;
        cout << "3. Buscar contacto" << endl;
        cout << "4. Eliminar contacto" << endl;
        cout << "5. Historial de operaciones" << endl;
        cout << "6. Contactos pendientes" << endl;
        cout << "7. Transferir contactos pendientes" << endl;
        cout << "8. Arbol de contactos" << endl;
        cout << "9. Salir" << endl;
        cout << "10. Busqueda binaria\n";
        cout << "11. Mostrar lista enlazada\n";
        cout << "12. Modificar contacto" << endl;
        cout << "13. Buscar contacto por telefono" << endl;
        cout << "14. Agregar contacto pendiente" << endl;
        cout << "15. Transferir contactos pendientes" << endl;
        cout << "Seleccione una opcion: ";

        cin >> opcion;

        switch (opcion)
        {
        case 1:
            agregarContacto();
            break;
        case 2:
            ordenarContactos();
            mostrarContactos();
            break;

        case 3:
            buscarContacto();
            break;
        case 4:
            eliminarContacto();
            break;

        case 5:
            mostrarHistorial();
            break;

        case 6:
            mostrarCola();
            break;
        case 7:
            eliminarDeCola();
            break;

        case 8:
            cout << "\n--- ARBOL DE CONTACTOS ---\n";

            cout << "\nRECORRIDO PREORDEN:\n";
            mostrarPreorden(raiz);

            cout << "\nRECORRIDO INORDEN:\n";
            mostrarInorden(raiz);

            break;

        case 9:
            cout << "Saliendo del programa..." << endl;
            break;

        case 10:
            busquedaBinaria();
            break;

        case 11:
            mostrarListaEnlazada();
            break;
        case 12:
            modificarContacto();
            break;
        case 13:
            buscarPorTelefono();
            break;
        case 14:
            agregarContactoPendiente();
            break;

        case 15:
            transferirContactosPendientes();
            break;
        default:
            cout << "Opcion no valida." << endl;
        }

    } while (opcion != 9);

    return 0;
}

