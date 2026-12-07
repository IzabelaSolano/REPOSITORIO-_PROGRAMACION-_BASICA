// Grupo 4 - Proyecto #2 - CONSTRU - PUMA
// Programacion Basica 
// Licenciado : Heber De Jesus Aguilera Rivera 
// Integrantes del grupo:
// 1. Kevin Antonio Sanchez Leon - 20231004812
// 2. Iris Izabela Solano Amador - 20231003826
// 3. Yeison cristino ordoñez posadas 20231002806
// 4. Dania Maricela Carranza Salgado - 20181007873



#include <iostream> // Entrada y salida de datos (cin y cout)
#include <string>   // Manejo de cadenas de texto
#include <iomanip>  // Formato de tablas y numeros decimales
#include <cctype>   // Validacion y conversion de caracteres
#include <vector>   // Manejo de arreglos dinamicos
#include <ctime>    // Obtencion de la fecha del sistema
#include <sstream>  // Permite almacenar textos con formato
#include <fstream>  // Creacion y escritura de archivos TXT
#include <cstdlib>  // Ejecucion de comandos del sistema
#include <cmath>    // Funciones matematicas para redondear valores

// Permite utilizar cin, cout, string y otros elementos
// de la biblioteca estandar sin escribir std::.
using namespace std;

const int MAX_CLIENTES = 100;
const int NUM_PRODUCTOS = 4;

// --- VECTORES DE INVENTARIO ---
string prodNombres[NUM_PRODUCTOS] = {"Martillo", "Destornillador", "Pala", "Cinta metrica"};
double prodPrecios[NUM_PRODUCTOS] = {50.00, 40.00, 100.00, 30.00};
int prodStock[NUM_PRODUCTOS] = {150, 200, 80, 120};

// --- VECTORES DE CLIENTES ---
string cliNombres[MAX_CLIENTES];
int cliEdades[MAX_CLIENTES];
char cliSexos[MAX_CLIENTES];
string cliTipos[MAX_CLIENTES];
string cliMetodosPago[MAX_CLIENTES];
bool cliPagoEfectivo[MAX_CLIENTES];
bool cliComproProd[MAX_CLIENTES][NUM_PRODUCTOS];

int totalClientes = 0;

// --- VECTORES DEL CARRITO ACTUAL ---
int carritoCant[NUM_PRODUCTOS] = {0, 0, 0, 0};

// Vector dinamico que almacena las posiciones
// de los productos agregados al carrito.
vector<int> carritoProductos;

// Almacena el dia seleccionado para calcular los descuentos.
// El valor 0 indica que no se ha seleccionado ningun dia.
int diaCompra = 0;

// Almacena la posicion del cliente asociado a la compra.
// El valor -1 indica que no hay un cliente seleccionado.
int clienteCompra = -1;

// Contador que identifica cada factura generada.
// Comienza en 1 y aumenta despues de cada venta exitosa.
int numeroFactura = 1;

// --- FUNCIONES AUXILIARES DE VALIDACION ---
bool esNombreValido(const string &texto)
{
    if (texto.empty())
        return false;
    bool tieneLetra = false;
    for (size_t i = 0; i < texto.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (isdigit(c))
        {
            return false; // Si pone numeros, formato invalido
        }
        if (isalpha(c))
        {
            tieneLetra = true;
        }
        else if (c != ' ')
        {
            return false;
        }
    }
    return tieneLetra;
}

bool esEnteroValido(const string &texto, int &numero)
{
    if (texto.empty())
        return false;
    size_t inicio = 0;
    if (texto[0] == '-')
    {
        if (texto.length() == 1)
            return false;
        inicio = 1;
    }
    for (size_t i = inicio; i < texto.length(); i++)
    {
        if (!isdigit(static_cast<unsigned char>(texto[i])))
        {
            return false;
        }
    }
    try
    {
        long long val = stoll(texto);
        if (val < -2000000000LL || val > 2000000000LL)
            return false;
        numero = static_cast<int>(val);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool esDoubleValido(const string &texto, double &numero)
{
    if (texto.empty())
        return false;
    bool puntoVisto = false;
    bool digitoVisto = false;
    size_t inicio = 0;
    if (texto[0] == '-')
    {
        inicio = 1;
    }
    for (size_t i = inicio; i < texto.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (isdigit(c))
        {
            digitoVisto = true;
        }
        else if (c == '.' && !puntoVisto)
        {
            puntoVisto = true;
        }
        else
        {
            return false;
        }
    }
    if (!digitoVisto)
        return false;
    try
    {
        numero = stod(texto);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// --- VALIDACION DE MONTOS MONETARIOS ---
// Verifica que el monto sea numerico, no sea negativo
// y tenga como maximo dos decimales.

bool esMontoValido(string texto, double &monto)
{
    // Reutiliza la funcion de validacion de numeros decimales.
    if (!esDoubleValido(texto, monto))
    {
        return false;
    }

    // Evita el ingreso de cantidades negativas.
    if (monto < 0)
    {
        return false;
    }

    // Indica si se encontro el punto decimal.
    bool puntoEncontrado = false;

    // Contador de numeros despues del punto decimal.
    int decimales = 0;

    // Recorre cada caracter del texto ingresado.
    for (size_t i = 0; i < texto.length(); i++)
    {
        if (texto[i] == '.')
        {
            puntoEncontrado = true;
        }
        else if (puntoEncontrado)
        {
            // Cuenta los numeros despues del punto.
            decimales++;
        }
    }

    // Rechaza montos con mas de dos decimales.
    if (decimales > 2)
    {
        return false;
    }

    // Indica que el monto cumple las condiciones.
    return true;
}

string definirTipoCliente(int cantidadTotal)
{
    if (cantidadTotal >= 1 && cantidadTotal <= 5)
    {
        return "Detalle";
    }
    else if (cantidadTotal >= 6 && cantidadTotal <= 12)
    {
        return "Mayorista";
    }
    else if (cantidadTotal >= 13)
    {
        return "Empresa";
    }
    return "Sin definir";
}

int totalProductosCarrito()
{
    int suma = 0;
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        suma += carritoCant[i];
    }
    return suma;
}

double subtotalCarrito()
{
    double sub = 0.0;
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        sub += carritoCant[i] * prodPrecios[i];
    }
    return sub;
}

// --- LIMPIAR CARRITO DE COMPRA ---
// Restablece las cantidades y elimina todos los
// elementos del vector despues de finalizar la compra.

void limpiarCarrito()
{
    // Recorre el arreglo de cantidades de los productos.
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        // Restablece la cantidad de cada producto a cero.
        carritoCant[i] = 0;
    }

    // clear elimina todos los elementos del vector dinamico.
    carritoProductos.clear();
}

// --- MODULO 1: CLIENTES ---
void registrarCliente()
{
    if (totalClientes >= MAX_CLIENTES)
    {
        cout << "\nLimite de clientes registrados alcanzado.\n";
        return;
    }

    string nombre;
    while (true)
    {
        cout << "\nIngrese el nombre completo del cliente: ";
        getline(cin, nombre);
        if (!esNombreValido(nombre))
        {
            cout << "ERROR FORMATO INVALIDO\n";
        }
        else
        {
            break;
        }
    }

    string entradaEdad;
    int edad = 0;
    while (true)
    {
        cout << "Ingrese la edad del cliente (18 a 100): ";
        getline(cin, entradaEdad);
        if (!esEnteroValido(entradaEdad, edad))
        {
            cout << "FORMATO INVALIDO\n";
        }
        else if (edad < 18 || edad > 100)
        {
            cout << "EDAD INCORRECTA\n";
        }
        else
        {
            break;
        }
    }

    string entradaSexo;
    char sexo = ' ';
    while (true)
    {
        cout << "Ingrese el sexo del cliente (M o F): ";
        getline(cin, entradaSexo);
        if (entradaSexo.length() == 1)
        {
            char c = static_cast<char>(toupper(static_cast<unsigned char>(entradaSexo[0])));
            if (c == 'M' || c == 'F')
            {
                sexo = c;
                break;
            }
        }
        cout << "M o F\n";
    }

    cliNombres[totalClientes] = nombre;
    cliEdades[totalClientes] = edad;
    cliSexos[totalClientes] = sexo;
    cliTipos[totalClientes] = "Pendiente (se define al comprar)";
    cliMetodosPago[totalClientes] = "Ninguno";
    cliPagoEfectivo[totalClientes] = false;
    for (int j = 0; j < NUM_PRODUCTOS; j++)
    {
        cliComproProd[totalClientes][j] = false;
    }
    totalClientes++;

    cout << "\nCliente registrado con exito.\n";
}

// --- METODO DE BUSQUEDA LINEAL ---
// Recorre los clientes uno por uno para encontrar
// coincidencias con el nombre ingresado.

void buscarCliente()
{
    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        cout << "\nNo hay clientes registrados.\n";
        return;
    }

    string buscado;

    // Solicita el nombre completo o una parte del nombre.
    cout << "\nIngrese el nombre o parte del nombre a buscar: ";
    getline(cin, buscado);

    // Valida que el nombre no este vacio ni contenga numeros.
    if (!esNombreValido(buscado))
    {
        cout << "\nFORMATO INVALIDO\n";
        return;
    }

    // Convierte el texto buscado a minusculas.
    for (size_t i = 0; i < buscado.length(); i++)
    {
        buscado[i] = tolower(static_cast<unsigned char>(buscado[i]));
    }

    // Variable que indica si se encontro alguna coincidencia.
    bool encontrado = false;

    // BUSQUEDA LINEAL:
    // Recorre todos los clientes desde la posicion 0.
    for (int i = 0; i < totalClientes; i++)
    {
        // Copia el nombre para no modificar el registro original.
        string nombre = cliNombres[i];

        // Convierte la copia del nombre a minusculas.
        for (size_t j = 0; j < nombre.length(); j++)
        {
            nombre[j] = tolower(static_cast<unsigned char>(nombre[j]));
        }

        // find busca una coincidencia dentro del nombre.
        // string::npos indica que no existe coincidencia.
        if (nombre.find(buscado) != string::npos)
        {
            cout << "----------------------------------------\n";
            cout << "ID: " << (i + 1)
                 << " | Nombre: " << cliNombres[i]
                 << " | Edad: " << cliEdades[i]
                 << " | Sexo: " << cliSexos[i]
                 << " | Tipo: " << cliTipos[i] << "\n";

            // Indica que se encontro un cliente.
            encontrado = true;
        }
    }

    // Si se recorrio todo el arreglo sin encontrar coincidencias.
    if (!encontrado)
    {
        cout << "\nNo se encontro ningun cliente con ese criterio.\n";
    }
}

// --- METODO DE ORDENAMIENTO BURBUJA ---
// Ordena alfabeticamente los clientes sin modificar
// sus registros originales y retorna sus posiciones.
vector<int> mostrarClientes()
{
    // Vectores dinamicos auxiliares para el ordenamiento.
    vector<int> posiciones;
    vector<string> nombresOrden;

    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        cout << "\nNo hay clientes registrados.\n";
        return posiciones;
    }

    // Guarda las posiciones y nombres de los clientes.
    for (int i = 0; i < totalClientes; i++)
    {
        posiciones.push_back(i);
        nombresOrden.push_back(cliNombres[i]);

        // Convierte los nombres a minusculas para comparar.
        for (size_t j = 0; j < nombresOrden[i].length(); j++)
        {
            nombresOrden[i][j] = tolower(
                static_cast<unsigned char>(nombresOrden[i][j]));
        }
    }

    // METODO DE ORDENAMIENTO BURBUJA.
    for (int i = 0; i < totalClientes - 1; i++)
    {
        // Compara los nombres consecutivos.
        for (int j = 0; j < totalClientes - i - 1; j++)
        {
            if (nombresOrden[j] > nombresOrden[j + 1])
            {
                // Intercambia los nombres.
                string temporalNombre = nombresOrden[j];
                nombresOrden[j] = nombresOrden[j + 1];
                nombresOrden[j + 1] = temporalNombre;

                // Intercambia sus posiciones correspondientes.
                int temporalPosicion = posiciones[j];
                posiciones[j] = posiciones[j + 1];
                posiciones[j + 1] = temporalPosicion;
            }
        }
    }

    cout << "\n=== LISTA DE CLIENTES REGISTRADOS ===\n";

    // Muestra los clientes ordenados alfabeticamente.
    for (int i = 0; i < totalClientes; i++)
    {
        // Recupera la posicion original del cliente.
        int indice = posiciones[i];

        // Utiliza i + 1 para numerar consecutivamente la lista.
        cout << (i + 1) << ". " << cliNombres[indice]
             << " | Edad: " << cliEdades[indice]
             << " | Sexo: " << cliSexos[indice]
             << " | Tipo: " << cliTipos[indice] << "\n";
    }

    // Retorna las posiciones originales en orden alfabetico.
    return posiciones;
}

// Declaraciones anticipadas de las funciones de pantalla.
void limpiarPantalla();
void pausarPantalla();

// ==================================================
// MODULO DE CLIENTES
// Permite registrar, buscar y mostrar los clientes.
// ==================================================

void menuClientes()
{
    int opcion = 0;
    string entrada;

    // Mantiene activo el modulo de clientes.
    while (true)
    {
        limpiarPantalla();

        cout << "\n========== MODULO DE CLIENTES ==========\n";
        cout << "1. Ingresar cliente\n";
        cout << "2. Buscar cliente\n";
        cout << "3. Mostrar clientes\n";
        cout << "4. Regresar al menu principal\n";
        cout << "Seleccione una opcion: ";

        getline(cin, entrada);

        // Valida que la opcion sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFORMATO INVALIDO\n";
            pausarPantalla();
            continue;
        }

        // Ejecuta la funcion correspondiente.
        switch (opcion)
        {
        case 1:
            // Permite registrar un nuevo cliente.
            limpiarPantalla();
            cout << "\n===== REGISTRAR CLIENTE =====\n";
            registrarCliente();
            pausarPantalla();
            break;

        case 2:
            // Utiliza el metodo de busqueda lineal.
            limpiarPantalla();
            cout << "\n===== BUSCAR CLIENTE =====\n";
            buscarCliente();
            pausarPantalla();
            break;

        case 3:
            // Muestra los clientes ordenados alfabeticamente
            // mediante el metodo de ordenamiento burbuja.
            limpiarPantalla();
            mostrarClientes();
            pausarPantalla();
            break;

        case 4:
            // Finaliza el modulo de clientes.
            return;

        default:
            // Controla las opciones que no existen.
            cout << "\nOpcion no valida.\n";
            pausarPantalla();
        }
    }
}
// --- MODULO 2 Y 3: INVENTARIO Y CARRITO ---
// --- MODULO DE INVENTARIO ---
// Muestra las existencias, los productos reservados
// en el carrito y las unidades disponibles para comprar.

void mostrarInventario()
{
    cout << "\n============================= INVENTARIO ================================\n";

    // Encabezados de la tabla.
    // left alinea el texto a la izquierda.
    // setw establece el ancho de cada columna.
    cout << left
         << setw(8) << "No."
         << setw(20) << "Producto"
         << setw(16) << "Precio (L.)"
         << setw(16) << "Existencias"
         << setw(16) << "En carrito"
         << setw(12) << "Disponible" << "\n";

    cout << string(84, '-') << "\n";

    // Recorre todos los productos del inventario.
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        // Calcula las unidades disponibles restando
        // las cantidades reservadas en el carrito.
        int disponible = prodStock[i] - carritoCant[i];

        // Muestra la informacion de cada producto.
        cout << left
             << setw(8) << (i + 1)
             << setw(20) << prodNombres[i]
             << setw(16) << fixed << setprecision(2) << prodPrecios[i]
             << setw(16) << prodStock[i]
             << setw(16) << carritoCant[i]
             << setw(12) << disponible << "\n";
    }

    cout << string(84, '-') << "\n";
}
// --- METODO DE BUSQUEDA BINARIA ---
// Busca un producto por su codigo y retorna
// su posicion dentro del arreglo de inventario.

int buscarProductoBinario(int codigo)
{
    // Define la primera y ultima posicion del arreglo.
    int inicio = 0;
    int fin = NUM_PRODUCTOS - 1;

    // Repite la busqueda mientras existan posiciones por revisar.
    while (inicio <= fin)
    {
        // Calcula la posicion central del arreglo.
        int medio = (inicio + fin) / 2;

        // Los codigos comienzan en 1 y las posiciones en 0.
        int codigoMedio = medio + 1;

        // Verifica si el producto central es el buscado.
        if (codigoMedio == codigo)
        {
            // Retorna la posicion del producto encontrado.
            return medio;
        }

        // Si el codigo buscado es mayor, busca a la derecha.
        else if (codigoMedio < codigo)
        {
            inicio = medio + 1;
        }

        // Si el codigo buscado es menor, busca a la izquierda.
        else
        {
            fin = medio - 1;
        }
    }

    // Retorna -1 si no se encontro el producto.
    return -1;
}

void agregarAlCarrito()
{
    mostrarInventario();
    int numProd = 0;
    while (true)
    {
        cout << "\nIngrese el numero de producto (1-" << NUM_PRODUCTOS << ") o 0 para cancelar: ";
        string line;
        getline(cin, line);
        if (!esEnteroValido(line, numProd))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }
        if (numProd == 0)
            return;
        if (numProd < 1 || numProd > NUM_PRODUCTOS)
        {
            cout << "Producto fuera de rango.\n";
            continue;
        }
        break;
    }

    // Busca la posicion del producto mediante busqueda binaria.
    int idx = buscarProductoBinario(numProd);

    // Verifica si el producto fue encontrado.
    if (idx == -1)
    {
        cout << "\nProducto no encontrado.\n";
        return;
    }
    int maxPosible = prodStock[idx] - carritoCant[idx];
    if (maxPosible <= 0)
    {
        cout << "No hay mas unidades disponibles en inventario para " << prodNombres[idx] << ".\n";
        return;
    }

    int cant = 0;
    while (true)
    {
        cout << "Ingrese cantidad a agregar (0 para no agregar nada, max " << maxPosible << "): ";
        string line;
        getline(cin, line);
        if (!esEnteroValido(line, cant))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }
        if (cant < 0)
        {
            cout << "La cantidad no puede ser negativa.\n";
            continue;
        }
        if (cant == 0)
        {
            cout << "Se ingreso 0: no se agrego ninguna unidad de " << prodNombres[idx] << ".\n";
            return;
        }
        if (cant > maxPosible)
        {
            cout << "Excede la cantidad disponible en inventario (" << maxPosible << " disponibles).\n";
            continue;
        }
        // Verifica si el producto se agrega por primera vez.
        if (carritoCant[idx] == 0)
        {
            // push_back agrega la posicion del producto
            // al final del vector dinamico del carrito.
            carritoProductos.push_back(idx);
        }

        // Acumula las unidades del producto seleccionado.
        carritoCant[idx] += cant;
        cout << "Agregado: " << cant << " x " << prodNombres[idx] << " al carrito.\n";
        break;
    }
}

// --- ELIMINAR PRODUCTOS DEL CARRITO ---
// Utiliza pop_back y erase para eliminar productos
// del vector dinamico y recuperar su disponibilidad.

void eliminarDelCarrito()
{
    // empty verifica si el vector esta vacio.
    if (carritoProductos.empty())
    {
        cout << "\nEl carrito esta vacio.\n";
        return;
    }

    cout << "\n===== ELIMINAR PRODUCTOS =====\n";

    // Recorre el vector dinamico del carrito.
    // size devuelve la cantidad de elementos del vector.
    for (size_t i = 0; i < carritoProductos.size(); i++)
    {
        // Obtiene la posicion original del producto.
        int indice = carritoProductos[i];

        cout << (indice + 1) << ". "
             << prodNombres[indice]
             << " | Cantidad: " << carritoCant[indice]
             << "\n";
    }

    cout << "0. Regresar\n";

    int opcion;
    int indice;
    string entrada;

    // Solicita el producto que se desea eliminar.
    while (true)
    {
        cout << "\nSeleccione el producto: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }

        // Permite regresar sin modificar el carrito.
        if (opcion == 0)
        {
            return;
        }

        // Utiliza el metodo de busqueda binaria.
        indice = buscarProductoBinario(opcion);

        // Verifica que el producto exista.
        if (indice == -1)
        {
            cout << "Producto no valido.\n";
            continue;
        }

        // Verifica que el producto este en el carrito.
        if (carritoCant[indice] == 0)
        {
            cout << "Este producto no esta en el carrito.\n";
            continue;
        }

        break;
    }

    int cantidad;

    // Solicita la cantidad de unidades a eliminar.
    while (true)
    {
        cout << "\nProducto: " << prodNombres[indice] << "\n";
        cout << "Cantidad en carrito: "
             << carritoCant[indice] << "\n";

        cout << "Cantidad a eliminar (0 para cancelar): ";
        getline(cin, entrada);

        // Valida la cantidad ingresada.
        if (!esEnteroValido(entrada, cantidad))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }

        if (cantidad == 0)
        {
            return;
        }

        // Evita cantidades negativas o superiores
        // a las existentes en el carrito.
        if (cantidad < 0 || cantidad > carritoCant[indice])
        {
            cout << "Cantidad no valida.\n";
            continue;
        }

        // Disminuye las unidades del producto.
        carritoCant[indice] -= cantidad;

        // Si no quedan unidades, elimina el producto
        // completamente del vector dinamico.
        if (carritoCant[indice] == 0)
        {
            // BUSQUEDA LINEAL:
            // Localiza la posicion del producto en el vector.
            for (size_t i = 0; i < carritoProductos.size(); i++)
            {
                if (carritoProductos[i] == indice)
                {
                    // Verifica si es el ultimo elemento.
                    if (i == carritoProductos.size() - 1)
                    {
                        // Elimina el ultimo elemento del vector.
                        carritoProductos.pop_back();
                    }
                    else
                    {
                        // Elimina el elemento de la posicion i.
                        carritoProductos.erase(
                            carritoProductos.begin() + i);
                    }

                    // Finaliza la busqueda.
                    break;
                }
            }

            cout << "\nProducto eliminado completamente.\n";
        }
        else
        {
            cout << "\nUnidades eliminadas: " << cantidad << "\n";
            cout << "Unidades restantes: "
                 << carritoCant[indice] << "\n";
        }

        break;
    }
}
// ==================================================
// FUNCION PARA REDONDEAR MONTOS MONETARIOS
// Permite trabajar con cantidades de dos decimales.
// ==================================================

double redondearMonto(double monto)
{
    // Multiplica por 100 para trabajar con los centavos.
    // round redondea al numero entero mas cercano.
    // Divide entre 100 para recuperar el valor monetario.
    return round(monto * 100.0) / 100.0;
}
// ==================================================
// FUNCION PARA CALCULAR DESCUENTOS
// Calcula los descuentos segun el tipo de cliente,
// dia de compra, productos, edad, sexo y metodo de pago.
// ==================================================

double calcularDescuentos(double subtotal, string tipoCliente,
                          int dia, int idxCli, int opcionPago,
                          string descNombres[],
                          double descMontos[], int &numDesc)
{
    // Acumula el valor monetario de los descuentos.
    double totalDescuentoMonto = 0.0;

    // Inicializa el contador de descuentos aplicados.
    numDesc = 0;

    // DESCUENTO 1: CLIENTE DETALLE (2%).
    // Aplica los miercoles y viernes si compra cinta metrica.
    if (tipoCliente == "Detalle" &&
        (dia == 3 || dia == 5) &&
        carritoCant[3] > 0)
    {
        descNombres[numDesc] = "Descuento Detalle (2%)";

        // Calcula el 2% del subtotal.
        descMontos[numDesc] = subtotal * 0.02;

        // Acumula el descuento y aumenta el contador.
        totalDescuentoMonto += descMontos[numDesc];
        numDesc++;
    }

    // DESCUENTO 2: CLIENTE MAYORISTA (4%).
    // Aplica sabados y domingos si compra martillo
    // o destornillador.
    if (tipoCliente == "Mayorista" &&
        (dia == 6 || dia == 7) &&
        (carritoCant[0] > 0 || carritoCant[1] > 0))
    {
        descNombres[numDesc] = "Descuento Mayorista (4%)";

        descMontos[numDesc] = subtotal * 0.04;

        totalDescuentoMonto += descMontos[numDesc];
        numDesc++;
    }

    // DESCUENTO 3: CLIENTE EMPRESA (8%).
    // Aplica los lunes pagando con tarjeta de credito VISA.
    // La opcion 2 corresponde a VISA.
    if (tipoCliente == "Empresa" &&
        dia == 1 && opcionPago == 2)
    {
        descNombres[numDesc] = "Descuento Empresa (8%)";

        descMontos[numDesc] = subtotal * 0.08;

        totalDescuentoMonto += descMontos[numDesc];
        numDesc++;
    }

    // DESCUENTO 4: ADULTO MAYOR (6%).
    // Aplica cuando el cliente es mayor de 60 anios.
    if (cliEdades[idxCli] > 60)
    {
        descNombres[numDesc] = "Descuento Adulto Mayor (6%)";

        descMontos[numDesc] = subtotal * 0.06;

        totalDescuentoMonto += descMontos[numDesc];
        numDesc++;
    }

    // DESCUENTO 5: MUJER (6%).
    // Aplica sabados y domingos pagando en efectivo.
    // La opcion 1 corresponde al efectivo.
    if (cliSexos[idxCli] == 'F' &&
        (dia == 6 || dia == 7) &&
        opcionPago == 1)
    {
        descNombres[numDesc] = "Descuento Mujer (6%)";

        descMontos[numDesc] = subtotal * 0.06;

        totalDescuentoMonto += descMontos[numDesc];
        numDesc++;
    }

    // Retorna la suma de todos los descuentos aplicados.
    return totalDescuentoMonto;
}

// ==================================================
// PREFACTURA DEL CARRITO DE COMPRA
// Muestra los productos, datos del cliente, descuentos,
// impuestos y total antes de confirmar la facturacion.
// ==================================================

void verVistaPreviaCarrito(int opcionPago, string fecha, string diaNombre)
{
    // Verifica que existan productos en el carrito.
    if (carritoProductos.empty())
    {
        cout << "\nEl carrito esta vacio.\n";
        return;
    }

    // Verifica que exista un cliente seleccionado.
    if (clienteCompra < 0 || clienteCompra >= totalClientes)
    {
        cout << "\nNo hay un cliente seleccionado.\n";
        return;
    }

    // Obtiene la cantidad total de unidades.
    int totalUnd = totalProductosCarrito();

    // Determina el tipo de cliente segun la cantidad comprada.
    string tipoCliente = definirTipoCliente(totalUnd);

    // Obtiene el subtotal de todos los productos.
    double subtotal = subtotalCarrito();

    // Arreglos para almacenar los descuentos aplicados.
    string descNombres[5];
    double descMontos[5];
    int numDesc = 0;

    // Reutiliza la misma funcion de descuentos de facturacion.
    double totalDescuentoMonto = calcularDescuentos(
        subtotal,
        tipoCliente,
        diaCompra,
        clienteCompra,
        opcionPago,
        descNombres,
        descMontos,
        numDesc);

    // Calcula y redondea el subtotal despues de los descuentos.
    double baseGravable = redondearMonto(
        subtotal - totalDescuentoMonto);

    // Evita que el subtotal gravado sea negativo.
    if (baseGravable < 0)
    {
        baseGravable = 0;
    }

    // Calcula el 15% de impuesto y redondea a dos decimales.
    double isv = redondearMonto(baseGravable * 0.15);

    // Suma el subtotal gravado y el impuesto.
    double totalPagar = redondearMonto(baseGravable + isv);

    // Identifica el nombre del metodo de pago seleccionado.
    string metodoPago;

    switch (opcionPago)
    {
    case 1:
        metodoPago = "Efectivo";
        break;

    case 2:
        metodoPago = "Tarjeta de credito VISA";
        break;

    case 3:
        metodoPago = "Tarjeta de credito MASTERCARD";
        break;

    case 4:
        metodoPago = "Tarjeta de debito";
        break;
    }

    // Establece el formato monetario con dos decimales.
    cout << fixed << setprecision(2);

    // Encabezado de la prefactura.
    cout << "\n==========================================================\n";
    cout << "                 FERRETERIA CONSTRU PUMA\n";
    cout << "                        PREFACTURA\n";
    cout << "==========================================================\n";

    // Informacion general de la compra.
    cout << "Fecha: " << fecha << "\n";
    cout << "Dia de compra: " << diaNombre << "\n";
    cout << "Cliente: " << cliNombres[clienteCompra] << "\n";
    cout << "Tipo de cliente: " << tipoCliente << "\n";
    cout << "Metodo de pago: " << metodoPago << "\n";

    cout << "----------------------------------------------------------\n";

    // Encabezados de la tabla de productos.
    cout << left
         << setw(20) << "Producto"
         << setw(10) << "Cantidad"
         << setw(14) << "Precio L."
         << setw(14) << "Subtotal L." << "\n";

    cout << "----------------------------------------------------------\n";

    // Recorre el vector dinamico del carrito de compra.
    for (size_t i = 0; i < carritoProductos.size(); i++)
    {
        // Obtiene la posicion original del producto.
        int indice = carritoProductos[i];

        // Calcula el subtotal individual del producto.
        double subtotalProducto =
            carritoCant[indice] * prodPrecios[indice];

        // Muestra el detalle del producto.
        cout << left
             << setw(20) << prodNombres[indice]
             << setw(10) << carritoCant[indice]
             << setw(14) << prodPrecios[indice]
             << setw(14) << subtotalProducto << "\n";
    }

    cout << "----------------------------------------------------------\n";
    cout << "Total de unidades: " << totalUnd << "\n";

    // Muestra los descuentos solamente cuando existen.
    if (numDesc > 0)
    {
        cout << "\nDESCUENTOS APLICADOS\n";

        // Recorre los descuentos obtenidos de la funcion.
        for (int i = 0; i < numDesc; i++)
        {
            cout << left << setw(40) << descNombres[i]
                 << "L. " << descMontos[i] << "\n";
        }
    }

    cout << "----------------------------------------------------------\n";

    // Desglose de los valores monetarios de la compra.
    cout << left << setw(30) << "Subtotal:"
         << "L. " << subtotal << "\n";

    // Muestra el total de descuentos si corresponde.
    if (numDesc > 0)
    {
        cout << setw(30) << "Total descuentos:"
             << "L. " << totalDescuentoMonto << "\n";
    }

    cout << setw(30) << "Subtotal gravado:"
         << "L. " << baseGravable << "\n";

    cout << setw(30) << "Subtotal exento:"
         << "L. " << 0.00 << "\n";

    cout << setw(30) << "ISV (15%):"
         << "L. " << isv << "\n";

    cout << "----------------------------------------------------------\n";

    cout << setw(30) << "TOTAL A PAGAR:"
         << "L. " << totalPagar << "\n";

    cout << "==========================================================\n";
}
// --- SELECCION DEL METODO DE PAGO ---
// Permite seleccionar el metodo de pago antes de facturar.
// Recibe el tipo de cliente para validar el uso de debito.

int seleccionarMetodoPago(string tipoCliente)
{
    int opcionPago;
    string entrada;

    // Repite el menu hasta seleccionar una opcion valida.
    while (true)
    {
        cout << "\n========== METODO DE PAGO ==========\n";
        cout << "1. Efectivo\n";
        cout << "2. Tarjeta de credito VISA\n";
        cout << "3. Tarjeta de credito MASTERCARD\n";
        cout << "4. Tarjeta de debito\n";
        cout << "0. Regresar\n";

        cout << "Seleccione una opcion: ";
        getline(cin, entrada);

        // Valida que la opcion sea un numero entre 0 y 4.
        if (!esEnteroValido(entrada, opcionPago) ||
            opcionPago < 0 || opcionPago > 4)
        {
            cout << "\nFORMATO INVALIDO\n";
            continue;
        }

        // Permite regresar antes de generar la factura.
        if (opcionPago == 0)
        {
            return 0;
        }

        // Valida que solamente los mayoristas
        // puedan utilizar tarjeta de debito.
        if (opcionPago == 4 && tipoCliente != "Mayorista")
        {
            cout << "\nTarjeta de debito exclusiva para mayoristas.\n";
            continue;
        }

        // Retorna el metodo de pago seleccionado.
        return opcionPago;
    }
}

// --- GENERAR NOMBRE DEL ARCHIVO ---
// Recibe el numero de factura y genera su nombre en formato TXT.

string generarNombreFactura(int numero)
{
    // Almacena el nombre del archivo con formato.
    ostringstream nombre;

    // Completa el numero con ceros hasta seis digitos.
    nombre << "Factura_"
           << setfill('0') << setw(6)
           << numero << ".txt";

    // Retorna el nombre como una cadena de texto.
    return nombre.str();
}

// --- RECUPERAR NUMERACION DE FACTURAS ---
// Busca el siguiente numero de factura disponible
// para evitar sobrescribir archivos existentes.

void recuperarNumeroFactura()
{
    while (true)
    {
        // Genera el nombre correspondiente al numero actual.
        string nombre = generarNombreFactura(numeroFactura);

        // Intenta abrir el archivo para lectura.
        ifstream archivo(nombre);

        // Si el archivo no se puede abrir, termina la busqueda.
        if (!archivo.is_open())
        {
            return;
        }

        // Cierra el archivo existente.
        archivo.close();

        // Avanza al siguiente numero de factura.
        numeroFactura++;
    }
}

//----FACTURACION DE COMPRA----
// Recibe el metodo de pago, la fecha y el dia de compra.
void facturar(int opcionPago, string fecha, string diaNombre)
{
    if (totalClientes == 0)
    {
        cout << "\nERROR: No se puede facturar porque no hay clientes registrados.\n";
        return;
    }
    int cantTotal = totalProductosCarrito();
    if (cantTotal <= 0)
    {
        cout << "\nERROR: Debe seleccionar al menos un producto en el carrito para facturar.\n";
        return;
    }

    // Validar que ningun producto exceda stock
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        if (carritoCant[i] > prodStock[i])
        {
            cout << "\nERROR: La cantidad de " << prodNombres[i] << " excede las existencias.\n";
            return;
        }
    }

    // Utiliza el cliente seleccionado en el modulo de compras.
    int idxCli = clienteCompra;

    // Verifica que el cliente seleccionado sea valido.
    if (idxCli < 0 || idxCli >= totalClientes)
    {
        cout << "\nNo hay un cliente seleccionado.\n";
        return;
    }

    // Utiliza el dia seleccionado al iniciar la compra.
    int dia = diaCompra;

    // Verifica que el dia corresponda a un dia de la semana.
    if (dia < 1 || dia > 7)
    {
        cout << "\nDia de compra invalido.\n";
        return;
    }
    // Tipo de cliente definido por el programa segun cantidad de productos
    string tipoCliente = definirTipoCliente(cantTotal);
    cliTipos[idxCli] = tipoCliente;

    // Identifica el tipo de pago recibido como parametro.
    int opPago = 0;
    string marcaTarjeta = "";

    // Convierte la opcion seleccionada al formato utilizado
    // por las condiciones de descuentos y procesamiento de pagos.
    switch (opcionPago)
    {
    case 1:
        // Pago en efectivo.
        opPago = 1;
        break;

    case 2:
        // Pago con tarjeta de credito VISA.
        opPago = 2;
        marcaTarjeta = "VISA";
        break;

    case 3:
        // Pago con tarjeta de credito MASTERCARD.
        opPago = 2;
        marcaTarjeta = "MASTERCARD";
        break;

    case 4:
        // Pago con tarjeta de debito.
        opPago = 3;
        break;
    }
    // --- CALCULO DE DESCUENTOS ---

    // Obtiene el subtotal de los productos del carrito.
    double subtotal = subtotalCarrito();

    // Arreglos que almacenan la informacion de los descuentos.
    string descNombres[5];
    double descMontos[5];

    // Contador de descuentos aplicados.
    int numDesc = 0;

    // Reutiliza la funcion encargada de calcular los descuentos.
    double totalDescuentoMonto = calcularDescuentos(
        subtotal,
        tipoCliente,
        dia,
        idxCli,
        opcionPago,
        descNombres,
        descMontos,
        numDesc);

    // Calcula y redondea el subtotal despues de los descuentos.
    double baseGravable = redondearMonto(
        subtotal - totalDescuentoMonto);

    // Evita que el subtotal gravado sea negativo.
    if (baseGravable < 0)
    {
        baseGravable = 0;
    }

    // Calcula el 15% de impuesto y redondea a dos decimales.
    double isv = redondearMonto(baseGravable * 0.15);

    // Suma el subtotal gravado y el impuesto.
    double totalPagar = redondearMonto(baseGravable + isv);

    // Procesar pago segun tipo
    double montoEntregado = 0.0;
    double cambio = 0.0;

    if (opPago == 1)
    { // Efectivo
        while (true)
        {
            cout << "Total a pagar: L. " << fixed << setprecision(2) << totalPagar << "\n";
            cout << "Ingrese monto en efectivo: L. ";
            string line;
            getline(cin, line);
            // Valida que el monto ingresado sea correcto.
            if (!esMontoValido(line, montoEntregado))
            {
                cout << "MONTO INVALIDO. Maximo dos decimales.\n";
                continue;
            }
            if (montoEntregado < totalPagar)
            {
                cout << "El monto ingresado es insuficiente o genera cambio negativo. Ingrese un monto mayor o igual al total.\n";
                continue;
            }
            // Calcula el cambio y lo redondea a dos decimales.
            cambio = redondearMonto(montoEntregado - totalPagar);
            if (cambio < 0.0)
            {
                cout << "El cambio no puede ser negativo.\n";
                continue;
            }
            break;
        }
        // Registra el metodo de pago utilizado.
        cliMetodosPago[idxCli] = "Efectivo";
        // Indica que el cliente ha realizado una compra en efectivo.
        cliPagoEfectivo[idxCli] = true;
    }
    else if (opPago == 2)
    { // Tarjeta de credito
        while (true)
        {
            cout << "Monto exacto a cargar a tarjeta " << marcaTarjeta << ": L. " << fixed << setprecision(2) << totalPagar << "\n";
            cout << "Ingrese el monto exacto de la tarjeta: L. ";
            string line;
            getline(cin, line);
            // Valida que el monto ingresado sea correcto.
            if (!esMontoValido(line, montoEntregado))
            {
                cout << "MONTO INVALIDO. Maximo dos decimales.\n";
                continue;
            }
            // El pago con tarjeta debe coincidir exactamente
            // con el total de la factura.
            if (montoEntregado != totalPagar)
            {
                cout << "Debe ingresar el monto exacto: L. "
                     << fixed << setprecision(2) << totalPagar << "\n";

                continue;
            }

            // Los pagos con tarjeta no generan cambio.
            cambio = 0.0;
            break;
        }
        // Registra el ultimo metodo de pago utilizado por el cliente.
        cliMetodosPago[idxCli] = "Tarjeta de credito (" + marcaTarjeta + ")";

        // Se conserva el historial de compras realizadas en efectivo.
    }
    else
    { // Tarjeta de debito
        while (true)
        {
            cout << "Total a cargar a tarjeta de debito: L. " << fixed << setprecision(2) << totalPagar << "\n";
            cout << "Ingrese el monto: L. ";
            string line;
            getline(cin, line);
            // Valida que el monto ingresado sea correcto.
            if (!esMontoValido(line, montoEntregado))
            {
                cout << "MONTO INVALIDO. Maximo dos decimales.\n";
                continue;
            }
            // Verifica que el monto ingresado sea exactamente
            // igual al total de la factura.
            if (montoEntregado != totalPagar)
            {
                cout << "Debe ingresar el monto exacto: L. "
                     << fixed << setprecision(2) << totalPagar << "\n";

                // Repite la solicitud si el monto es incorrecto.
                continue;
            }

            // Los pagos con tarjeta no generan cambio.
            cambio = 0.0;

            // Finaliza el ciclo cuando el pago es valido.
            break;
        }
        // Registra el ultimo metodo de pago utilizado por el cliente.
        cliMetodosPago[idxCli] = "Tarjeta de debito";

        // Se conserva el historial de compras realizadas en efectivo.
    }

    // Actualizar inventario y registro de compras del cliente
    for (int i = 0; i < NUM_PRODUCTOS; i++)
    {
        if (carritoCant[i] > 0)
        {
            prodStock[i] -= carritoCant[i];
            cliComproProd[idxCli][i] = true;
        }
    }

    // ==================================================
    // IMPRESION DE FACTURA
    // Muestra los datos de la compra una vez realizado el pago.
    // ==================================================

    // Informa al usuario que el pago fue procesado correctamente.
    cout << "\nPago realizado exitosamente.\n";

    // Simula el proceso de impresion de la factura.
    cout << "Imprimiendo factura...\n";
    // Comprueba que el numero de factura este disponible
    // antes de generar el contenido y el nombre del archivo.
    recuperarNumeroFactura();

    // Almacena todo el contenido de la factura en memoria.
    // Permite reutilizar el mismo texto para mostrarlo
    // en consola y guardarlo en un archivo TXT.
    ostringstream contenidoFactura;

    // Establece el formato monetario de dos decimales
    // para todo el contenido de la factura.
    contenidoFactura << fixed << setprecision(2);

    // Encabezado de la factura.
    contenidoFactura << "\n==========================================================\n";
    contenidoFactura << "                 FERRETERIA CONSTRU PUMA\n";
    contenidoFactura << "                          FACTURA\n";
    contenidoFactura << "==========================================================\n";

    // Muestra el numero correlativo de la factura.
    // right alinea el numero a la derecha.
    // setfill rellena los espacios con ceros.
    // setw establece un ancho minimo de seis caracteres.
    contenidoFactura << "No. de factura: "
                     << right << setfill('0') << setw(6)
                     << numeroFactura << setfill(' ') << left << "\n";
    // Informacion general de la compra.
    contenidoFactura << "Fecha: " << fecha << "\n";
    contenidoFactura << "Dia de compra: " << diaNombre << "\n";
    contenidoFactura << "Cliente: " << cliNombres[idxCli] << "\n";
    contenidoFactura << "Tipo de cliente: " << tipoCliente << "\n";
    contenidoFactura << "Metodo de pago: " << cliMetodosPago[idxCli] << "\n";

    contenidoFactura << "----------------------------------------------------------\n";

    // Encabezados de la tabla de productos.
    // setw establece el ancho de cada columna.
    contenidoFactura << left
                     << setw(20) << "Producto"
                     << setw(10) << "Cantidad"
                     << setw(14) << "Precio L."
                     << setw(14) << "Subtotal L." << "\n";

    contenidoFactura << "----------------------------------------------------------\n";

    // Recorre el vector dinamico de productos del carrito.
    for (size_t i = 0; i < carritoProductos.size(); i++)
    {
        // Obtiene la posicion original del producto.
        int indice = carritoProductos[i];

        // Calcula el subtotal individual del producto.
        double subtotalProducto =
            carritoCant[indice] * prodPrecios[indice];

        // Muestra los datos del producto en forma de tabla.
        contenidoFactura << left
                         << setw(20) << prodNombres[indice]
                         << setw(10) << carritoCant[indice]
                         << setw(14) << prodPrecios[indice]
                         << setw(14) << subtotalProducto << "\n";
    }

    contenidoFactura << "----------------------------------------------------------\n";
    contenidoFactura << "Total de unidades: " << cantTotal << "\n";

    // Muestra los descuentos solamente si fueron aplicados.
    if (numDesc > 0)
    {
        contenidoFactura << "\nDESCUENTOS APLICADOS\n";

        // Recorre los descuentos registrados.
        for (int i = 0; i < numDesc; i++)
        {
            contenidoFactura << left
                             << setw(40) << descNombres[i]
                             << "L. " << descMontos[i] << "\n";
        }
    }

    contenidoFactura << "----------------------------------------------------------\n";

    // Desglose de los valores monetarios de la factura.
    contenidoFactura << left << setw(30) << "Subtotal:"
                     << "L. " << subtotal << "\n";

    // Muestra el total de descuentos si corresponde.
    if (numDesc > 0)
    {
        contenidoFactura << setw(30) << "Total descuentos:"
                         << "L. " << totalDescuentoMonto << "\n";
    }

    // Muestra la base sobre la cual se calcula el impuesto.
    contenidoFactura << setw(30) << "Subtotal gravado:"
                     << "L. " << baseGravable << "\n";

    // Los productos del inventario no estan exentos de ISV.
    contenidoFactura << setw(30) << "Subtotal exento:"
                     << "L. " << 0.00 << "\n";

    // Muestra el impuesto calculado.
    contenidoFactura << setw(30) << "ISV (15%):"
                     << "L. " << isv << "\n";

    contenidoFactura << "----------------------------------------------------------\n";

    // Muestra el total definitivo de la compra.
    contenidoFactura << setw(30) << "TOTAL PAGADO:"
                     << "L. " << totalPagar << "\n";

    // Si el pago fue en efectivo, muestra el dinero
    // recibido y el cambio entregado al cliente.
    if (opPago == 1)
    {
        contenidoFactura << setw(30) << "Efectivo recibido:"
                         << "L. " << montoEntregado << "\n";

        contenidoFactura << setw(30) << "Cambio:"
                         << "L. " << cambio << "\n";
    }

    contenidoFactura << "==========================================================\n";
    contenidoFactura << "                  GRACIAS POR SU COMPRA\n";
    contenidoFactura << "==========================================================\n";

    // Muestra en consola todo el contenido de la factura.
    cout << contenidoFactura.str();

    // Reutiliza la funcion que genera el nombre del archivo.
    string archivoTXT = generarNombreFactura(numeroFactura);

    // Verifica si ya existe una factura con ese nombre.
    ifstream archivoExistente(archivoTXT);

    if (archivoExistente.is_open())
    {
        archivoExistente.close();

        cout << "\nNo se exporto la factura porque el archivo ya existe.\n";
    }
    else
    {
        // Crea el archivo de texto.
        ofstream archivo(archivoTXT);

        // Verifica si el archivo pudo abrirse correctamente.
        if (archivo.is_open())
        {
            // Escribe todo el contenido de la factura.
            archivo << contenidoFactura.str();

            // Cierra el archivo despues de guardar los datos.
            archivo.close();

            if (archivo)
            {
                cout << "\nFactura exportada correctamente.\n";
                cout << "Archivo: " << archivoTXT << "\n";
            }
            else
            {
                cout << "\nError al guardar la factura.\n";
            }
        }
        else
        {
            cout << "\nError al crear el archivo de la factura.\n";
        }
    }

    // Incrementa el contador despues de completar
    // exitosamente la facturacion.
    numeroFactura++;
    // Vaciar el carrito despues de finalizar la compra.
    limpiarCarrito();
}

// ==================================================
// MODULO DE REPORTES
// Permite consultar el historial de compras de los
// clientes por producto y por pagos en efectivo.
// ==================================================

void menuReportes()
{
    int opcion;
    string entrada;

    // Mantiene activo el modulo de reportes.
    while (true)
    {
        limpiarPantalla();

        cout << "\n========== MODULO DE REPORTES ==========\n";
        cout << "1. Clientes que han comprado por producto\n";
        cout << "2. Clientes que han pagado en efectivo\n";
        cout << "3. Regresar al menu principal\n";
        cout << "Seleccione una opcion: ";
        getline(cin, entrada);

        // Valida que la opcion sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFORMATO INVALIDO\n";
            pausarPantalla();
            continue;
        }

        switch (opcion)
        {
        case 1:
        {
            limpiarPantalla();

            cout << "\n===== REPORTE POR PRODUCTO =====\n";

            // Muestra los productos registrados.
            for (int i = 0; i < NUM_PRODUCTOS; i++)
            {
                cout << (i + 1) << ". "
                     << prodNombres[i] << "\n";
            }

            cout << "0. Regresar\n";

            int codigo;

            cout << "Seleccione un producto: ";
            getline(cin, entrada);

            // Valida el codigo ingresado.
            if (!esEnteroValido(entrada, codigo))
            {
                cout << "\nFORMATO INVALIDO\n";
                pausarPantalla();
                break;
            }

            // Regresa al menu de reportes.
            if (codigo == 0)
            {
                break;
            }

            // Reutiliza el metodo de busqueda binaria.
            int indice = buscarProductoBinario(codigo);

            // Verifica que el producto exista.
            if (indice == -1)
            {
                cout << "\nProducto no valido.\n";
                pausarPantalla();
                break;
            }

            limpiarPantalla();

            cout << "\n===== REPORTE POR PRODUCTO =====\n";
            cout << "Producto: " << prodNombres[indice] << "\n";
            cout << string(65, '-') << "\n";

            // Encabezados de la tabla.
            cout << left
                 << setw(6) << "ID"
                 << setw(30) << "Cliente"
                 << setw(10) << "Edad"
                 << setw(10) << "Sexo" << "\n";

            cout << string(65, '-') << "\n";

            int contador = 0;

            // BUSQUEDA LINEAL:
            // Recorre los clientes para identificar
            // quienes han comprado el producto.
            for (int i = 0; i < totalClientes; i++)
            {
                if (cliComproProd[i][indice])
                {
                    cout << left
                         << setw(6) << (i + 1)
                         << setw(30) << cliNombres[i]
                         << setw(10) << cliEdades[i]
                         << setw(10) << cliSexos[i] << "\n";

                    // Cuenta los clientes encontrados.
                    contador++;
                }
            }

            // Verifica si no existen coincidencias.
            if (contador == 0)
            {
                cout << "Ningun cliente ha comprado este producto.\n";
            }

            cout << string(65, '-') << "\n";
            cout << "Total de clientes: " << contador << "\n";

            pausarPantalla();
            break;
        }

        case 2:
        {
            limpiarPantalla();

            cout << "\n===== CLIENTES QUE HAN PAGADO EN EFECTIVO =====\n";
            cout << string(65, '-') << "\n";

            // Encabezados de la tabla.
            cout << left
                 << setw(6) << "ID"
                 << setw(30) << "Cliente"
                 << setw(10) << "Edad"
                 << setw(10) << "Sexo" << "\n";

            cout << string(65, '-') << "\n";

            int contador = 0;

            // BUSQUEDA LINEAL:
            // Recorre los clientes para identificar
            // quienes han realizado pagos en efectivo.
            for (int i = 0; i < totalClientes; i++)
            {
                if (cliPagoEfectivo[i] == true)
                {
                    cout << left
                         << setw(6) << (i + 1)
                         << setw(30) << cliNombres[i]
                         << setw(10) << cliEdades[i]
                         << setw(10) << cliSexos[i] << "\n";

                    contador++;
                }
            }

            // Verifica si existen clientes encontrados.
            if (contador == 0)
            {
                cout << "Ningun cliente ha pagado en efectivo.\n";
            }

            cout << string(65, '-') << "\n";
            cout << "Total de clientes: " << contador << "\n";

            pausarPantalla();
            break;
        }

        case 3:
            // Regresa al menu principal.
            return;

        default:
            // Controla las opciones no validas.
            cout << "\nOpcion no valida.\n";
            pausarPantalla();
        }
    }
}

// ==================================================
// FUNCIONES DE FECHA Y PANTALLA
// ==================================================

// Obtiene la fecha actual del sistema operativo.
string obtenerFecha()
{
    // Obtiene el tiempo actual del sistema.
    time_t ahora = time(0);

    // Convierte el tiempo a una fecha local.
    tm *fecha = localtime(&ahora);

    // Arreglo de caracteres para almacenar la fecha.
    // Se utilizan 11 espacios: 10 caracteres y el terminador.
    char formato[11];

    // Establece el formato dia/mes/anio.
    strftime(formato, sizeof(formato), "%d/%m/%Y", fecha);

    // Retorna la fecha como una cadena de texto.
    return formato;
}

// Convierte el numero seleccionado al nombre del dia.
string nombreDia(int dia)
{
    // Evalua el numero recibido y retorna su dia correspondiente.
    switch (dia)
    {
    case 1:
        return "Lunes";
    case 2:
        return "Martes";
    case 3:
        return "Miercoles";
    case 4:
        return "Jueves";
    case 5:
        return "Viernes";
    case 6:
        return "Sabado";
    case 7:
        return "Domingo";
    default:
        return "Dia invalido";
    }
}

// Permite seleccionar el dia de compra para aplicar descuentos.
int seleccionarDia()
{
    int dia;
    string entrada;

    // Repite el menu hasta que se ingrese un dia valido.
    while (true)
    {
        cout << "\n========== DIA DE COMPRA ==========\n";
        cout << "1. Lunes\n";
        cout << "2. Martes\n";
        cout << "3. Miercoles\n";
        cout << "4. Jueves\n";
        cout << "5. Viernes\n";
        cout << "6. Sabado\n";
        cout << "7. Domingo\n";
        cout << "8. Regresar al menu principal\n";
        cout << "Seleccione el dia: ";

        // Captura la entrada como texto para poder validarla.
        getline(cin, entrada);

        // Verifica que sea un numero entero entre 1 y 8.
        if (!esEnteroValido(entrada, dia) || dia < 1 || dia > 8)
        {
            cout << "\nFORMATO INVALIDO\n";

            // Regresa al inicio del ciclo.
            continue;
        }

        // Retorna el dia seleccionado y termina la funcion.
        return dia;
    }
}

// Limpia la consola para mejorar la presentacion del programa.
void limpiarPantalla()
{
    // Ejecuta el comando de limpieza de pantalla de Windows.
    system("cls");
}

// Detiene temporalmente el programa para leer los resultados.
void pausarPantalla()
{
    string entrada;

    cout << "\nPresione ENTER para continuar...";

    // Espera a que el usuario presione ENTER.
    getline(cin, entrada);
}

// --- SELECCION DEL CLIENTE ---
// Selecciona automaticamente al cliente si solo existe uno.
// Si existen varios, muestra la lista ordenada alfabeticamente
// y recupera la posicion original del cliente seleccionado.

int seleccionarClienteCompra()
{
    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        return -1;
    }

    // Si solamente existe un cliente, retorna
    // automaticamente la primera posicion del arreglo.
    if (totalClientes == 1)
    {
        return 0;
    }

    // Si existen varios clientes, muestra la lista.
    limpiarPantalla();

    cout << "\n===== SELECCIONAR CLIENTE =====\n";

    // Obtiene las posiciones de los clientes ordenados.
    vector<int> posiciones = mostrarClientes();

    cout << "\n0. Regresar\n";

    int opcion;
    string entrada;

    // Repite la solicitud hasta ingresar una opcion valida.
    while (true)
    {
        cout << "\nSeleccione el numero del cliente: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "FORMATO INVALIDO\n";
            continue;
        }

        // Permite cancelar la seleccion.
        if (opcion == 0)
        {
            return -1;
        }

        // Verifica que el cliente exista.
        if (opcion < 1 || opcion > totalClientes)
        {
            cout << "Cliente no valido.\n";
            continue;
        }

        // Retorna la posicion original del cliente seleccionado
        // utilizando el vector que contiene el orden alfabetico.
        return posiciones[opcion - 1];
    }
}

// --- MENU DEL CARRITO DE COMPRA ---
// Permite visualizar la prefactura y decidir
// si se desea facturar o regresar.

void menuCarrito()
{
    // Verifica si el vector del carrito esta vacio.
    if (carritoProductos.empty())
    {
        cout << "\nEl carrito esta vacio.\n";
        pausarPantalla();
        return;
    }

    // Determina el tipo de cliente segun las unidades del carrito.
    string tipoCliente = definirTipoCliente(totalProductosCarrito());

    limpiarPantalla();

    // Solicita el metodo de pago antes de mostrar la prefactura.
    int opcionPago = seleccionarMetodoPago(tipoCliente);

    // Si el usuario selecciona 0, regresa al modulo de compras
    // sin eliminar los productos del carrito.
    if (opcionPago == 0)
    {
        return;
    }

    // Guarda la fecha y el dia para utilizarlos tanto
    // en la prefactura como en la factura definitiva.
    string fecha = obtenerFecha();
    string diaNombre = nombreDia(diaCompra);

    int opcion;
    string entrada;

    // Mantiene activo el menu del carrito.
    while (true)
    {
        limpiarPantalla();

        // Genera la prefactura con los datos de la compra.
        verVistaPreviaCarrito(opcionPago, fecha, diaNombre);

        cout << "\n1. Facturar\n";
        cout << "2. Regresar\n";
        cout << "Seleccione una opcion: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFORMATO INVALIDO\n";
            pausarPantalla();
            continue;
        }

        // Ejecuta la opcion seleccionada.
        switch (opcion)
        {
        case 1:
            // Inicia el proceso de facturacion.
            limpiarPantalla();
            // Genera la factura utilizando los mismos datos
            // que fueron presentados en la prefactura.
            facturar(opcionPago, fecha, diaNombre);
            pausarPantalla();

            // Finaliza el menu del carrito.
            return;

        case 2:
            // Regresa sin modificar los productos.
            return;

        default:
            // Controla las opciones no validas.
            cout << "\nOpcion no valida.\n";
            pausarPantalla();
        }
    }
}

// --- MODULO DE COMPRAS ---
// Permite seleccionar el dia de compra, agregar y eliminar
// productos, consultar el carrito y acceder a facturacion.

void menuCompras()
{
    limpiarPantalla();

    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        cout << "\n========================================\n";
        cout << "Debe registrar un cliente para comprar.\n";
        cout << "========================================\n";

        pausarPantalla();
        limpiarPantalla();

        // Redirige al modulo de clientes.
        menuClientes();

        // Comprueba si se registro algun cliente.
        if (totalClientes == 0)
        {
            // Restablece los datos de la compra.
            diaCompra = 0;
            clienteCompra = -1;

            // Regresa al menu principal.
            return;
        }

        limpiarPantalla();
    }

    // Verifica si existe un dia seleccionado.
    if (diaCompra == 0)
    {
        // Solicita el dia para calcular los descuentos.
        diaCompra = seleccionarDia();

        // Permite cancelar la seleccion del dia.
        if (diaCompra == 8)
        {
            diaCompra = 0;
            clienteCompra = -1;

            return;
        }
    }

    // Verifica si existen clientes registrados.
    if (totalClientes == 0)
    {
        cout << "\n========================================\n";
        cout << "Debe registrar un cliente para comprar.\n";
        cout << "========================================\n";

        pausarPantalla();
        limpiarPantalla();

        // Redirige al modulo de clientes para registrar uno.
        menuClientes();

        // Verifica nuevamente si se registro algun cliente.
        if (totalClientes == 0)
        {
            // Regresa al menu principal si no se registro ninguno.
            return;
        }
    }

    // Verifica si todavia no existe un cliente asociado a la compra.
    if (clienteCompra == -1)
    {
        // Selecciona automaticamente al cliente si solo existe uno.
        // Si existen varios, solicita seleccionar su ID.
        clienteCompra = seleccionarClienteCompra();

        // Verifica si el usuario cancelo la seleccion.
        if (clienteCompra == -1)
        {
            // Restablece el dia de compra.
            diaCompra = 0;

            // Regresa al menu principal.
            return;
        }
    }
    int opcion;
    string entrada;

    // Mantiene activo el modulo de compras.
    while (true)
    {
        limpiarPantalla();

        cout << "\n========== MODULO DE COMPRAS ==========\n";

        // Muestra la fecha actual del sistema.
        cout << "Fecha: " << obtenerFecha() << "\n";

        // Muestra el dia seleccionado por el usuario.
        cout << "Dia de compra: " << nombreDia(diaCompra) << "\n";
        // Muestra el nombre del cliente asociado a la compra.
        cout << "Cliente: " << cliNombres[clienteCompra] << "\n";
        cout << "----------------------------------------\n";

        cout << "1. Agregar productos\n";
        cout << "2. Eliminar productos\n";
        cout << "3. Carrito de compra\n";
        cout << "4. Regresar al menu principal\n";
        cout << "Seleccione una opcion: ";
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFORMATO INVALIDO\n";
            pausarPantalla();
            continue;
        }

        // Ejecuta la funcion correspondiente a cada opcion.
        switch (opcion)
        {
        case 1:
            // Permite agregar productos al carrito.
            limpiarPantalla();
            agregarAlCarrito();
            pausarPantalla();
            break;

        case 2:
            // Permite eliminar productos del carrito.
            limpiarPantalla();
            eliminarDelCarrito();
            pausarPantalla();
            break;

        case 3:
            // Verifica si existen productos en el carrito.
            if (carritoProductos.empty())
            {
                cout << "\nEl carrito esta vacio.\n";
                pausarPantalla();
                break;
            }

            // Muestra la prefactura y permite facturar.
            menuCarrito();

            // Si la compra finalizo, restablece los datos
            // para permitir atender a otro cliente.
            if (carritoProductos.empty())
            {
                diaCompra = 0;
                clienteCompra = -1;
                return;
            }

            break;

        case 4:
            // Si no existen productos en el carrito,
            // restablece el dia y el cliente seleccionado.
            if (carritoProductos.empty())
            {
                diaCompra = 0;
                clienteCompra = -1;
            }

            // Regresa al menu principal.
            return;

        default:
            // Controla las opciones que no existen.
            cout << "\nOpcion no valida.\n";
            pausarPantalla();
        }
    }
}
// ==================================================
// MENU PRINCIPAL
// Punto de inicio del programa que permite acceder
// a los diferentes modulos del sistema.
// ==================================================

int main()
{
    // Variables para almacenar y validar la opcion ingresada.
    int opcion = 0;
    string entrada;
    // Recupera el siguiente numero de factura disponible
    // antes de mostrar el menu principal.
    recuperarNumeroFactura();

    // Mantiene el programa activo hasta seleccionar Salir.
    while (true)
    {
        // Limpia la pantalla antes de mostrar el menu.
        limpiarPantalla();

        cout << "\n****************************************************\n";
        cout << "     BIENVENIDOS A FERRETERIA CONSTRU PUMA\n";
        cout << "****************************************************\n";

        // Muestra la fecha actual mediante la libreria ctime.
        cout << "Fecha: " << obtenerFecha() << "\n";
        cout << "----------------------------------------------------\n";

        cout << "1. Clientes\n";
        cout << "2. Inventario\n";
        cout << "3. Comprar\n";
        cout << "4. Reportes\n";
        cout << "5. Salir\n";
        cout << "----------------------------------------------------\n";
        cout << "Seleccione una opcion: ";

        // Captura la opcion como una cadena de texto.
        getline(cin, entrada);

        // Valida que la entrada sea un numero entero.
        if (!esEnteroValido(entrada, opcion))
        {
            cout << "\nFormato Invalido\n";
            pausarPantalla();

            // Regresa al inicio del ciclo.
            continue;
        }

        // Estructura de seleccion multiple que ejecuta
        // la funcion correspondiente a cada opcion.
        switch (opcion)
        {
        case 1:
            // Permite registrar, buscar y mostrar clientes.
            limpiarPantalla();
            menuClientes();
            break;

        case 2:
            // Reutiliza la funcion que muestra el inventario.
            limpiarPantalla();
            mostrarInventario();
            pausarPantalla();
            break;

        case 3:
            // Accede al modulo de compras.
            menuCompras();
            break;

        case 4:
            // Permite consultar los reportes de compras.
            limpiarPantalla();
            menuReportes();
            break;

        case 5:
            // Finaliza correctamente el programa.
            cout << "\nFeliz dia, regreses pronto!.\n";
            return 0;

        default:
            // Controla las opciones fuera del rango permitido.
            cout << "\nOpcion  invalida.\n";
            pausarPantalla();
        }
    }
}
