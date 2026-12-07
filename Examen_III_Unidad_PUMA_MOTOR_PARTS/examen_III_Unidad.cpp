// UNIVERSIDAD AUTÓNOMA DE HONDURAS
// DIA-044 Programacion Basica
// Seccion : 1900 
// Licenciado : Heber De Jesus Aguilera Rivera 
// EXAMEN #1 - PROGRAMA #1: AUTO REPUESTOS "PUMA MOTOR PARTS"
// Alumna : Iris Izabela Solano Amador 
// Numero de cuenta : 20231003826 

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
using namespace std;

// ==================================================
// CONSTANTES Y DATOS DEL SISTEMA
// ==================================================
const int MAX_CLIENTES = 100;
const int NUM_PROD = 12;
const int NUM_CAT = 4;
const int ANCHO = 74;
const double ISV = 0.15;
const double TASA_USD = 26.42;

// Posiciones de los productos usados en la promocion "Cambio de aceite".
const int IDX_FILTRO = 0;
const int IDX_ACEITE = 2;

string nombreCat[NUM_CAT] = {"Motor y Afinacion", "Frenos y Suspension",
                             "Electrico", "Accesorios"};
string nombreTipo[3] = {"Particular", "Taller", "Flotilla"};
string bancos[6] = {"BAC Honduras", "Banco Atlantida", "Banco Ficohsa",
                    "Banpais", "Banco de Occidente", "Davivienda"};

// --- VECTORES DE INVENTARIO ---
// El codigo del producto es su posicion + 1 (1 a 12).
string prodNombres[NUM_PROD] = {
    "Filtro de aceite", "Bujia (unidad)", "Aceite 10W-30 (litro)",
    "Pastillas de freno (juego)", "Disco de freno (unidad)", "Amortiguador (unidad)",
    "Bateria 12V", "Alternador", "Bombillo LED (unidad)",
    "Limpiaparabrisas (par)", "Aromatizante", "Cera para auto"};
int prodCategoria[NUM_PROD] = {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3};
double prodPrecios[NUM_PROD] = {120.00, 90.00, 180.00, 450.00, 900.00, 1200.00,
                                2500.00, 3800.00, 80.00, 250.00, 60.00, 150.00};
int prodStock[NUM_PROD] = {30, 80, 40, 25, 15, 12, 10, 6, 60, 20, 50, 25};
int prodPuntos[NUM_PROD] = {10, 8, 12, 25, 40, 50, 80, 100, 5, 15, 3, 8};

// --- VECTORES DE CLIENTES ---
string cliNombres[MAX_CLIENTES];
int cliEdades[MAX_CLIENTES];
char cliGeneros[MAX_CLIENTES];
int cliTipos[MAX_CLIENTES];   // 1 Particular, 2 Taller, 3 Flotilla
int cliPuntos[MAX_CLIENTES];  // Puntos acumulados del cliente
bool cliComproProd[MAX_CLIENTES][NUM_PROD];
int totalClientes = 0;

// --- CARRITO ACTUAL ---
int carritoCant[NUM_PROD] = {0};
vector<int> carritoProductos; // Posiciones de los productos agregados
int clienteCompra = -1;       // -1 indica que no hay cliente seleccionado
int numeroFactura = 1;        // Correlativo de facturas

// --- RESULTADOS DEL CALCULO DE LA COMPRA ACTUAL ---
double lineaBruto[NUM_PROD], lineaPct[NUM_PROD], lineaDesc[NUM_PROD], lineaNeto[NUM_PROD];
double catBruto[NUM_CAT], catDesc[NUM_CAT], catNeto[NUM_CAT];
double dTipo, dGenero, dEdad, dAceite, dVolumen;
double brutoTotal, descTotal, netoTotal, isvTotal, totalPagar;
int puntosCompra;

// --- ACUMULADORES PARA ESTADISTICAS ---
int vendidos[NUM_PROD] = {0};
double gananciaCat[NUM_CAT] = {0};
double totalDescuentos = 0;
double totalISV = 0;
double totalGeneral = 0;
int usoPago[2] = {0, 0}; // [0] Efectivo, [1] Transferencia

// ==================================================
// FUNCIONES DE PANTALLA
// ==================================================

// Limpia la consola para mejorar la presentacion del programa.
void limpiarPantalla()
{
    system("cls");
}

// Detiene temporalmente el programa para leer los resultados.
void pausarPantalla()
{
    string entrada;
    cout << "\nPresione ENTER para continuar...";
    getline(cin, entrada);
}

// Si la entrada se cierra (Ctrl+Z / Ctrl+D) se termina el programa
// para evitar ciclos infinitos.
void revisarEntrada()
{
    if (cin.eof())
    {
        cout << "\n  Entrada finalizada. Cerrando programa.\n";
        exit(0);
    }
}

// Dibuja una linea horizontal con el caracter indicado.
void linea(char c)
{
    cout << string(ANCHO, c) << "\n";
}

// Agrega espacios al inicio para centrar un texto.
string centrar(string texto)
{
    int espacios = (ANCHO - (int)texto.length()) / 2;
    if (espacios < 0)
        espacios = 0;
    return string(espacios, ' ') + texto;
}

// Muestra un titulo centrado entre lineas.
void titulo(string texto)
{
    linea('=');
    cout << centrar(texto) << "\n";
    linea('=');
}

// Obtiene la fecha actual del sistema (dia/mes/anio).
string obtenerFecha()
{
    time_t ahora = time(0);
    tm *fecha = localtime(&ahora);
    char formato[11];
    strftime(formato, sizeof(formato), "%d/%m/%Y", fecha);
    return formato;
}

// ==================================================
// FUNCIONES DE VALIDACION Y LECTURA
// ==================================================

// Valida que el nombre tenga solo letras y espacios.
// Los caracteres mayores a 127 (tildes y enie) se aceptan como letras.
bool esNombreValido(const string &texto)
{
    if (texto.empty())
        return false;
    bool tieneLetra = false;
    for (size_t i = 0; i < texto.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (isalpha(c) || c >= 128)
            tieneLetra = true;
        else if (c != ' ')
            return false;
    }
    return tieneLetra;
}

// Valida que el texto sea un numero entero positivo (maximo 9 digitos).
bool esEnteroValido(const string &texto, int &numero)
{
    if (texto.empty() || texto.length() > 9)
        return false;
    for (size_t i = 0; i < texto.length(); i++)
    {
        if (!isdigit(static_cast<unsigned char>(texto[i])))
            return false;
    }
    numero = stoi(texto);
    return true;
}

// Valida un monto: numerico, mayor que cero y con maximo dos decimales.
bool esMontoValido(const string &texto, double &monto)
{
    if (texto.empty() || texto.length() > 12)
        return false;
    bool punto = false, digito = false;
    int decimales = 0;
    for (size_t i = 0; i < texto.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (isdigit(c))
        {
            digito = true;
            if (punto)
                decimales++;
        }
        else if (c == '.' && !punto)
            punto = true;
        else
            return false;
    }
    if (!digito || decimales > 2)
        return false;
    monto = stod(texto);
    return monto > 0;
}

// Redondea un monto a dos decimales.
double redondearMonto(double monto)
{
    return round(monto * 100.0) / 100.0;
}

// Lee una linea de texto mostrando un mensaje.
string leerLinea(string mensaje)
{
    string texto;
    cout << mensaje;
    getline(cin, texto);
    revisarEntrada();
    return texto;
}

// Repite la solicitud hasta recibir un entero dentro del rango.
int pedirEntero(string mensaje, int minimo, int maximo)
{
    int valor;
    while (true)
    {
        string entrada = leerLinea(mensaje);
        if (esEnteroValido(entrada, valor) && valor >= minimo && valor <= maximo)
            return valor;
        cout << "  >> FORMATO INVALIDO. Ingrese un numero entre "
             << minimo << " y " << maximo << ".\n";
    }
}

// Repite la solicitud hasta recibir un monto valido.
double pedirMonto(string mensaje)
{
    double monto;
    while (true)
    {
        string entrada = leerLinea(mensaje);
        if (esMontoValido(entrada, monto))
            return monto;
        cout << "  >> MONTO INVALIDO. Ingrese un numero mayor que 0 con maximo dos decimales.\n";
    }
}

// Repite la solicitud hasta recibir un nombre valido.
string pedirNombre(string mensaje)
{
    string nombre;
    while (true)
    {
        nombre = leerLinea(mensaje);
        if (esNombreValido(nombre))
            return nombre;
        cout << "  >> FORMATO INVALIDO. Use solo letras y espacios.\n";
    }
}

// Pregunta S/N y retorna true si la respuesta es S.
bool leerSiNo(string mensaje)
{
    while (true)
    {
        string r = leerLinea(mensaje);
        if (!r.empty())
        {
            char c = toupper(static_cast<unsigned char>(r[0]));
            if (c == 'S')
                return true;
            if (c == 'N')
                return false;
        }
        cout << "  >> Responda con S o N.\n";
    }
}

// Solicita el genero del cliente.
char pedirGenero()
{
    while (true)
    {
        string r = leerLinea("Genero (M = Masculino, F = Femenino): ");
        if (r.length() == 1)
        {
            char c = toupper(static_cast<unsigned char>(r[0]));
            if (c == 'M' || c == 'F')
                return c;
        }
        cout << "  >> Ingrese M o F.\n";
    }
}

// ==================================================
// MODULO 1: CLIENTES
// ==================================================

// Muestra la tabla de tipos de cliente y su beneficio.
void mostrarTiposCliente()
{
    cout << "\n";
    titulo("TIPO DE CLIENTE");
    cout << "  " << left << setw(5) << "N." << setw(14) << "Tipo" << "Beneficio principal\n";
    cout << "  " << string(ANCHO - 4, '-') << "\n";
    cout << "  " << left << setw(5) << "1" << setw(14) << "Particular" << "5% de descuento en Accesorios\n";
    cout << "  " << left << setw(5) << "2" << setw(14) << "Taller" << "10% de descuento en Motor y Afinacion\n";
    cout << "  " << left << setw(5) << "3" << setw(14) << "Flotilla" << "12% de descuento en Frenos y Suspension\n";
    linea('-');
}

// Registra un cliente nuevo. Retorna true si se registro correctamente.
bool registrarCliente()
{
    if (totalClientes >= MAX_CLIENTES)
    {
        cout << "\nLimite de clientes registrados alcanzado.\n";
        return false;
    }

    string nombre = pedirNombre("\nNombre completo del cliente: ");
    int edad = pedirEntero("Edad del cliente (18 a 100): ", 18, 100);
    char genero = pedirGenero();
    mostrarTiposCliente();
    int tipo = pedirEntero("Seleccione el tipo de cliente (1-3): ", 1, 3);

    cliNombres[totalClientes] = nombre;
    cliEdades[totalClientes] = edad;
    cliGeneros[totalClientes] = genero;
    cliTipos[totalClientes] = tipo;
    cliPuntos[totalClientes] = 0;
    for (int j = 0; j < NUM_PROD; j++)
        cliComproProd[totalClientes][j] = false;
    totalClientes++;

    cout << "\nCliente registrado con exito.\n";
    return true;
}

// --- BUSQUEDA LINEAL ---
// Recorre los clientes uno por uno buscando coincidencias en el nombre.
void buscarCliente()
{
    if (totalClientes == 0)
    {
        cout << "\nNo hay clientes registrados.\n";
        return;
    }

    string buscado = leerLinea("\nIngrese el nombre o parte del nombre a buscar: ");
    if (!esNombreValido(buscado))
    {
        cout << "\nFORMATO INVALIDO\n";
        return;
    }

    // Convierte el texto buscado a minusculas.
    for (size_t i = 0; i < buscado.length(); i++)
        buscado[i] = tolower(static_cast<unsigned char>(buscado[i]));

    bool encontrado = false;
    for (int i = 0; i < totalClientes; i++)
    {
        // Copia el nombre para no modificar el registro original.
        string nombre = cliNombres[i];
        for (size_t j = 0; j < nombre.length(); j++)
            nombre[j] = tolower(static_cast<unsigned char>(nombre[j]));

        // find busca la coincidencia; string::npos indica que no existe.
        if (nombre.find(buscado) != string::npos)
        {
            cout << "ID: " << (i + 1) << " | " << cliNombres[i]
                 << " | Edad: " << cliEdades[i]
                 << " | Genero: " << cliGeneros[i]
                 << " | Tipo: " << nombreTipo[cliTipos[i] - 1]
                 << " | Puntos: " << cliPuntos[i] << "\n";
            encontrado = true;
        }
    }

    if (!encontrado)
        cout << "\nNo se encontro ningun cliente con ese criterio.\n";
}

// --- ORDENAMIENTO BURBUJA ---
// Ordena alfabeticamente los clientes sin modificar sus registros
// originales y retorna sus posiciones.
vector<int> mostrarClientes()
{
    vector<int> posiciones;
    vector<string> nombresOrden;

    if (totalClientes == 0)
    {
        cout << "\nNo hay clientes registrados.\n";
        return posiciones;
    }

    // Guarda las posiciones y los nombres en minusculas para comparar.
    for (int i = 0; i < totalClientes; i++)
    {
        posiciones.push_back(i);
        nombresOrden.push_back(cliNombres[i]);
        for (size_t j = 0; j < nombresOrden[i].length(); j++)
            nombresOrden[i][j] = tolower(static_cast<unsigned char>(nombresOrden[i][j]));
    }

    // Metodo de burbuja: compara nombres consecutivos e intercambia.
    for (int i = 0; i < totalClientes - 1; i++)
    {
        for (int j = 0; j < totalClientes - i - 1; j++)
        {
            if (nombresOrden[j] > nombresOrden[j + 1])
            {
                string tempNombre = nombresOrden[j];
                nombresOrden[j] = nombresOrden[j + 1];
                nombresOrden[j + 1] = tempNombre;

                int tempPos = posiciones[j];
                posiciones[j] = posiciones[j + 1];
                posiciones[j + 1] = tempPos;
            }
        }
    }

    cout << "\n=== LISTA DE CLIENTES REGISTRADOS ===\n";
    for (int i = 0; i < totalClientes; i++)
    {
        int indice = posiciones[i];
        cout << (i + 1) << ". " << cliNombres[indice]
             << " | Edad: " << cliEdades[indice]
             << " | Genero: " << cliGeneros[indice]
             << " | Tipo: " << nombreTipo[cliTipos[indice] - 1] << "\n";
    }
    return posiciones;
}

void menuClientes()
{
    while (true)
    {
        limpiarPantalla();
        titulo("MODULO DE CLIENTES");
        cout << "  1. Ingresar cliente\n";
        cout << "  2. Buscar cliente\n";
        cout << "  3. Mostrar clientes\n";
        cout << "  4. Regresar al menu principal\n";
        linea('-');
        int opcion = pedirEntero("Seleccione una opcion: ", 1, 4);

        switch (opcion)
        {
        case 1:
            limpiarPantalla();
            titulo("REGISTRAR CLIENTE");
            registrarCliente();
            pausarPantalla();
            break;
        case 2:
            limpiarPantalla();
            titulo("BUSCAR CLIENTE");
            buscarCliente();
            pausarPantalla();
            break;
        case 3:
            limpiarPantalla();
            mostrarClientes();
            pausarPantalla();
            break;
        case 4:
            return;
        }
    }
}

// ==================================================
// MODULO 2: INVENTARIO
// ==================================================

// Muestra el inventario agrupado por categoria, con las unidades
// reservadas en el carrito y las disponibles para comprar.
void mostrarInventario()
{
    titulo("PUMA MOTOR PARTS - INVENTARIO");
    for (int c = 0; c < NUM_CAT; c++)
    {
        cout << "\n  [ " << nombreCat[c] << " ]\n";
        cout << left << setw(6) << "COD" << setw(30) << "PRODUCTO"
             << right << setw(12) << "PRECIO" << setw(9) << "EXIST."
             << setw(9) << "CARRITO" << setw(8) << "DISP." << "\n";
        cout << string(ANCHO, '-') << "\n";
        for (int i = 0; i < NUM_PROD; i++)
        {
            if (prodCategoria[i] == c)
            {
                int disponible = prodStock[i] - carritoCant[i];
                cout << left << setw(6) << (i + 1) << setw(30) << prodNombres[i]
                     << right << fixed << setprecision(2) << setw(12) << prodPrecios[i]
                     << setw(9) << prodStock[i] << setw(9) << carritoCant[i]
                     << setw(8) << disponible;
                if (disponible == 0)
                    cout << " AGOTADO";
                cout << "\n";
            }
        }
    }
    cout << "\n";
    linea('-');
    cout << "  PROMOS: Aceite + Filtro = 8% extra en ambos | Mas de 5 unidades = 3% extra\n";
    linea('-');
}

// --- BUSQUEDA BINARIA ---
// Busca un producto por su codigo y retorna su posicion en el arreglo.
int buscarProductoBinario(int codigo)
{
    int inicio = 0;
    int fin = NUM_PROD - 1;
    while (inicio <= fin)
    {
        int medio = (inicio + fin) / 2;
        int codigoMedio = medio + 1; // Los codigos empiezan en 1
        if (codigoMedio == codigo)
            return medio;
        else if (codigoMedio < codigo)
            inicio = medio + 1;
        else
            fin = medio - 1;
    }
    return -1; // No se encontro el producto
}

// ==================================================
// CARRITO DE COMPRA
// ==================================================

int totalProductosCarrito()
{
    int suma = 0;
    for (int i = 0; i < NUM_PROD; i++)
        suma += carritoCant[i];
    return suma;
}

// Restablece cantidades y elimina los elementos del vector.
void limpiarCarrito()
{
    for (int i = 0; i < NUM_PROD; i++)
        carritoCant[i] = 0;
    carritoProductos.clear();
}

void agregarAlCarrito()
{
    mostrarInventario();
    int codigo = pedirEntero("\nCodigo del producto (1-12) o 0 para cancelar: ", 0, NUM_PROD);
    if (codigo == 0)
        return;

    int idx = buscarProductoBinario(codigo);
    if (idx == -1)
    {
        cout << "\nProducto no encontrado.\n";
        return;
    }

    int disponible = prodStock[idx] - carritoCant[idx];
    cout << "Producto: " << prodNombres[idx] << " (disponibles: " << disponible << ")\n";
    if (disponible <= 0)
    {
        cout << "\n>> Stock insuficiente. No quedan unidades disponibles.\n";
        return;
    }

    int cantidad = pedirEntero("Cantidad a comprar (0 para cancelar): ", 0, 100000);
    if (cantidad == 0)
    {
        cout << "No se agrego ninguna unidad.\n";
        return;
    }
    if (cantidad > disponible)
    {
        cout << "\n>> Stock insuficiente. Solo hay " << disponible << " unidades disponibles.\n";
        return;
    }

    // Si el producto es nuevo en el carrito, se guarda su posicion.
    if (carritoCant[idx] == 0)
        carritoProductos.push_back(idx);
    carritoCant[idx] += cantidad;
    cout << "\n>> Agregado: " << cantidad << " x " << prodNombres[idx] << " al carrito.\n";
}

void eliminarDelCarrito()
{
    if (carritoProductos.empty())
    {
        cout << "\nEl carrito esta vacio.\n";
        return;
    }

    titulo("ELIMINAR PRODUCTOS");
    for (size_t i = 0; i < carritoProductos.size(); i++)
    {
        int indice = carritoProductos[i];
        cout << "  " << (indice + 1) << ". " << prodNombres[indice]
             << " | Cantidad: " << carritoCant[indice] << "\n";
    }
    cout << "  0. Regresar\n";

    int indice;
    while (true)
    {
        int opcion = pedirEntero("\nSeleccione el codigo del producto: ", 0, NUM_PROD);
        if (opcion == 0)
            return;
        indice = buscarProductoBinario(opcion);
        if (indice == -1 || carritoCant[indice] == 0)
        {
            cout << "Ese producto no esta en el carrito.\n";
            continue;
        }
        break;
    }

    cout << "\nProducto: " << prodNombres[indice] << " | En carrito: " << carritoCant[indice] << "\n";
    int cantidad = pedirEntero("Cantidad a eliminar (0 para cancelar): ", 0, carritoCant[indice]);
    if (cantidad == 0)
        return;

    carritoCant[indice] -= cantidad;

    // Si ya no quedan unidades, se elimina la posicion del vector.
    if (carritoCant[indice] == 0)
    {
        for (size_t i = 0; i < carritoProductos.size(); i++)
        {
            if (carritoProductos[i] == indice)
            {
                if (i == carritoProductos.size() - 1)
                    carritoProductos.pop_back();
                else
                    carritoProductos.erase(carritoProductos.begin() + i);
                break;
            }
        }
        cout << "\nProducto eliminado completamente.\n";
    }
    else
    {
        cout << "\nUnidades eliminadas: " << cantidad << " | Restantes: " << carritoCant[indice] << "\n";
    }
}

// ==================================================
// DESCUENTOS Y CALCULO DE LA COMPRA
// ==================================================

// Descuento segun el tipo de cliente y la categoria del producto.
double pctCliente(int tipo, int cat)
{
    if (tipo == 1 && cat == 3)
        return 5; // Particular -> Accesorios
    if (tipo == 2 && cat == 0)
        return 10; // Taller -> Motor y Afinacion
    if (tipo == 3 && cat == 1)
        return 12; // Flotilla -> Frenos y Suspension
    return 0;
}

// Descuento adicional segun el genero y la categoria.
double pctGenero(char genero, int cat)
{
    if (genero == 'F' && cat == 3)
        return 10; // Mujeres -> Accesorios
    if (genero == 'M' && cat == 1)
        return 5; // Hombres -> Frenos y Suspension
    return 0;
}

// Descuento general de tercera edad (60 anios o mas).
double pctEdad(int edad)
{
    if (edad >= 60)
        return 10;
    return 0;
}

// Calcula todos los valores de la compra actual y los guarda
// en las variables globales (lineas, categorias, descuentos y totales).
void calcularCarrito(int idx)
{
    dTipo = dGenero = dEdad = dAceite = dVolumen = 0;
    brutoTotal = netoTotal = 0;
    puntosCompra = 0;
    for (int c = 0; c < NUM_CAT; c++)
        catBruto[c] = catDesc[c] = catNeto[c] = 0;

    // Promocion cambio de aceite: debe llevar Aceite Y Filtro.
    bool promoAceite = carritoCant[IDX_ACEITE] > 0 && carritoCant[IDX_FILTRO] > 0;

    for (size_t i = 0; i < carritoProductos.size(); i++)
    {
        int p = carritoProductos[i];
        int q = carritoCant[p];
        int c = prodCategoria[p];

        double bruto = prodPrecios[p] * q;
        double pt = pctCliente(cliTipos[idx], c);
        double pg = pctGenero(cliGeneros[idx], c);
        double pe = pctEdad(cliEdades[idx]);
        double pa = 0;
        if (promoAceite && (p == IDX_ACEITE || p == IDX_FILTRO))
            pa = 8;
        double pv = 0;
        if (q > 5)
            pv = 3;

        // Cada descuento se redondea a dos decimales.
        double mTipo = redondearMonto(bruto * pt / 100.0);
        double mGenero = redondearMonto(bruto * pg / 100.0);
        double mEdad = redondearMonto(bruto * pe / 100.0);
        double mAceite = redondearMonto(bruto * pa / 100.0);
        double mVolumen = redondearMonto(bruto * pv / 100.0);

        dTipo += mTipo;
        dGenero += mGenero;
        dEdad += mEdad;
        dAceite += mAceite;
        dVolumen += mVolumen;

        lineaBruto[p] = bruto;
        lineaPct[p] = pt + pg + pe + pa + pv;
        lineaDesc[p] = mTipo + mGenero + mEdad + mAceite + mVolumen;
        lineaNeto[p] = bruto - lineaDesc[p];

        catBruto[c] += bruto;
        catDesc[c] += lineaDesc[p];
        catNeto[c] += lineaNeto[p];

        brutoTotal += bruto;
        netoTotal += lineaNeto[p];
        puntosCompra += prodPuntos[p] * q;
    }

    descTotal = brutoTotal - netoTotal;
    isvTotal = redondearMonto(netoTotal * ISV); // ISV despues de descuentos
    totalPagar = redondearMonto(netoTotal + isvTotal);
}

// ==================================================
// PREFACTURA Y FACTURA
// ==================================================

// Fila del desglose de descuentos con el monto alineado a la derecha.
string filaDesglose(string etiqueta, double monto)
{
    ostringstream f;
    f << fixed << setprecision(2);
    double mostrar = 0.0;
    if (monto > 0)
        mostrar = -monto;
    f << "    " << left << setw(ANCHO - 8 - 14) << etiqueta
      << right << setw(11) << mostrar << " Lps\n";
    return f.str();
}

// Fila de totales con etiqueta a la izquierda y valor a la derecha.
string filaTotal(string etiqueta, double valor, string unidad)
{
    ostringstream f;
    f << fixed << setprecision(2);
    f << "  " << left << setw(ANCHO - 20) << etiqueta
      << right << setw(14) << valor << " " << unidad << "\n";
    return f.str();
}

// Arma el texto de la prefactura o la factura (numero = 0 en prefactura).
// El mismo texto se muestra en consola y se guarda en el archivo TXT.
string armarDocumento(int idx, string tituloDoc, string fecha, int numero, string metodoTexto)
{
    ostringstream out;
    out << fixed << setprecision(2);

    out << string(ANCHO, '=') << "\n";
    out << centrar("PUMA MOTOR PARTS") << "\n";
    out << centrar(tituloDoc) << "\n";
    out << string(ANCHO, '=') << "\n";
    if (numero > 0)
    {
        out << "  No. de factura : " << right << setfill('0') << setw(6) << numero
            << setfill(' ') << "\n";
    }
    out << "  Fecha          : " << fecha << "\n";
    out << "  Cliente        : " << cliNombres[idx] << "\n";
    out << "  Tipo           : " << nombreTipo[cliTipos[idx] - 1]
        << "   Genero: " << cliGeneros[idx] << "   Edad: " << cliEdades[idx] << "\n";
    out << "  Metodo de pago : " << metodoTexto << "\n";
    out << string(ANCHO, '-') << "\n";

    // Se imprime por categoria (area) con su subtotal.
    for (int c = 0; c < NUM_CAT; c++)
    {
        bool hayLineas = false;
        for (size_t i = 0; i < carritoProductos.size(); i++)
        {
            int p = carritoProductos[i];
            if (prodCategoria[p] != c)
                continue;

            if (!hayLineas)
            {
                hayLineas = true;
                out << "\n  >> " << nombreCat[c] << "\n";
                out << "  " << left << setw(5) << "COD" << setw(28) << "PRODUCTO"
                    << right << setw(5) << "CANT" << setw(10) << "PRECIO"
                    << setw(11) << "BRUTO" << setw(7) << "DESC%" << setw(12) << "NETO" << "\n";
                out << "  " << string(ANCHO - 4, '-') << "\n";
            }
            out << "  " << left << setw(5) << (p + 1) << setw(28) << prodNombres[p]
                << right << setw(5) << carritoCant[p] << setw(10) << prodPrecios[p]
                << setw(11) << lineaBruto[p]
                << setw(7) << (to_string((int)lineaPct[p]) + "%")
                << setw(12) << lineaNeto[p] << "\n";
        }

        if (hayLineas)
        {
            out << "  " << string(ANCHO - 4, '-') << "\n";
            out << "  Subtotal " << left << setw(21) << nombreCat[c] << right
                << " Bruto:" << setw(9) << catBruto[c]
                << "  Desc:-" << setw(8) << catDesc[c]
                << "  Neto:" << setw(9) << catNeto[c] << "\n";
        }
    }

    out << "\n" << string(ANCHO, '-') << "\n";
    out << "  DESGLOSE DE DESCUENTOS\n";
    out << filaDesglose("Por tipo de cliente (" + nombreTipo[cliTipos[idx] - 1] + ")", dTipo);
    out << filaDesglose("Por genero", dGenero);
    out << filaDesglose("Por tercera edad (60 anios o mas)", dEdad);
    out << filaDesglose("Promo Cambio de aceite (8%)", dAceite);
    out << filaDesglose("Promo por volumen (3%)", dVolumen);
    out << "    " << string(ANCHO - 8, '.') << "\n";
    out << filaDesglose("TOTAL DESCUENTOS", descTotal);
    out << string(ANCHO, '-') << "\n";

    out << filaTotal("Subtotal bruto", brutoTotal, "Lps");
    out << filaTotal("(-) Descuentos", descTotal, "Lps");
    out << filaTotal("Subtotal neto (sin ISV)", netoTotal, "Lps");
    out << filaTotal("(+) ISV 15%", isvTotal, "Lps");
    out << string(ANCHO, '=') << "\n";
    out << filaTotal("TOTAL A PAGAR (Lempiras)", totalPagar, "Lps");
    out << filaTotal("TOTAL A PAGAR (Dolares, 1 USD = 26.42 Lps)", totalPagar / TASA_USD, "USD");
    out << string(ANCHO, '=') << "\n";
    return out.str();
}

// Genera el nombre del archivo: Factura_000001.txt
string generarNombreFactura(int numero)
{
    ostringstream nombre;
    nombre << "Factura_" << setfill('0') << setw(6) << numero << ".txt";
    return nombre.str();
}

// Busca el siguiente numero de factura disponible
// para no sobrescribir archivos existentes.
void recuperarNumeroFactura()
{
    while (true)
    {
        ifstream archivo(generarNombreFactura(numeroFactura));
        if (!archivo.is_open())
            return;
        archivo.close();
        numeroFactura++;
    }
}

// ==================================================
// METODOS DE PAGO
// ==================================================

// Muestra el menu de metodos de pago. Retorna 0 si el usuario regresa.
int seleccionarMetodoPago()
{
    titulo("METODO DE PAGO");
    cout << "  1. Efectivo\n";
    cout << "  2. Transferencia\n";
    cout << "  0. Regresar\n";
    linea('-');
    return pedirEntero("Seleccione una opcion: ", 0, 2);
}

// Pago en efectivo: pide el monto recibido y calcula el cambio.
// Retorna el texto con el detalle del pago para la factura.
string pagoEfectivo(double total)
{
    cout << "\n";
    titulo("PAGO EN EFECTIVO");
    cout << fixed << setprecision(2);
    cout << "  Total a pagar: " << total << " Lps\n\n";

    double recibido;
    while (true)
    {
        recibido = pedirMonto("  Monto recibido (Lps): ");
        if (recibido >= total)
            break;
        cout << "  >> Monto insuficiente. Faltan " << (total - recibido) << " Lps.\n";
    }
    double cambio = redondearMonto(recibido - total);

    ostringstream detalle;
    detalle << "  DETALLE DEL PAGO (EFECTIVO)\n";
    detalle << filaTotal("Efectivo recibido", recibido, "Lps");
    detalle << filaTotal("Cambio", cambio, "Lps");
    return detalle.str();
}

// Muestra la lista de bancos y retorna el nombre del banco elegido.
string seleccionarBanco(string tituloMenu)
{
    cout << "\n  " << tituloMenu << "\n";
    for (int i = 0; i < 6; i++)
        cout << "    " << (i + 1) << ". " << bancos[i] << "\n";
    int opcion = pedirEntero("  Seleccione el banco (1-6): ", 1, 6);
    return bancos[opcion - 1];
}

// Valida el numero de comprobante: solo letras y numeros, de 4 a 20 caracteres.
string pedirReferencia()
{
    while (true)
    {
        string ref = leerLinea("\n  Numero de comprobante / referencia: ");
        bool valida = ref.length() >= 4 && ref.length() <= 20;
        for (size_t i = 0; i < ref.length() && valida; i++)
        {
            if (!isalnum(static_cast<unsigned char>(ref[i])))
                valida = false;
        }
        if (valida)
            return ref;
        cout << "  >> Referencia invalida. Use de 4 a 20 letras o numeros, sin espacios.\n";
    }
}

// Pago por transferencia: banco de emision, banco de destino,
// comprobante y monto exacto, con confirmacion antes de registrar.
// Retorna el texto con el detalle del pago para la factura.
string pagoTransferencia(double total)
{
    cout << "\n";
    titulo("PAGO POR TRANSFERENCIA");
    cout << fixed << setprecision(2);
    cout << "  Monto exacto a transferir: " << total << " Lps\n";

    string emisor, destino, referencia;
    double monto;
    bool confirmado = false;

    while (!confirmado)
    {
        emisor = seleccionarBanco("BANCO DE EMISION (banco desde donde transfiere el cliente)");
        destino = seleccionarBanco("BANCO DE DESTINO (banco que recibe el pago)");
        referencia = pedirReferencia();

        // El monto debe ser exactamente el total de la compra.
        while (true)
        {
            monto = pedirMonto("  Monto transferido (Lps): ");
            if (fabs(monto - total) < 0.005)
                break;
            cout << "  >> El monto debe ser EXACTAMENTE " << total << " Lps.\n";
        }

        cout << "\n";
        linea('-');
        cout << "  RESUMEN DE LA TRANSFERENCIA\n";
        linea('-');
        cout << "  " << left << setw(24) << "Banco de emision:" << emisor << "\n";
        cout << "  " << left << setw(24) << "Banco de destino:" << destino << "\n";
        cout << "  " << left << setw(24) << "No. comprobante:" << referencia << "\n";
        cout << "  " << left << setw(24) << "Monto transferido:" << monto << " Lps\n";
        linea('-');

        confirmado = leerSiNo("  Los datos son correctos? (S/N): ");
        if (!confirmado)
            cout << "\n  Vuelva a ingresar los datos de la transferencia.\n";
    }

    cout << "\n";
    linea('*');
    cout << "  TRANSFERENCIA REGISTRADA CORRECTAMENTE  -  Ref: " << referencia << "\n";
    linea('*');

    ostringstream detalle;
    detalle << "  DETALLE DEL PAGO (TRANSFERENCIA)\n";
    detalle << "  " << left << setw(24) << "Banco de emision:" << emisor << "\n";
    detalle << "  " << left << setw(24) << "Banco de destino:" << destino << "\n";
    detalle << "  " << left << setw(24) << "No. comprobante:" << referencia << "\n";
    detalle << fixed << setprecision(2);
    detalle << "  " << left << setw(24) << "Monto transferido:" << monto << " Lps\n";
    return detalle.str();
}

// ==================================================
// FACTURACION
// ==================================================

// Procesa el pago, actualiza inventario, puntos y estadisticas,
// muestra la factura y la guarda en un archivo TXT.
void facturar(int metodo, string fecha)
{
    int idx = clienteCompra;
    string metodoTexto = (metodo == 1) ? "Efectivo" : "Transferencia";

    calcularCarrito(idx);

    // Cobro segun el metodo seleccionado.
    string detallePago;
    if (metodo == 1)
        detallePago = pagoEfectivo(totalPagar);
    else
        detallePago = pagoTransferencia(totalPagar);

    // Control de inventario: descuenta lo vendido.
    for (int i = 0; i < NUM_PROD; i++)
    {
        if (carritoCant[i] > 0)
        {
            prodStock[i] -= carritoCant[i];
            vendidos[i] += carritoCant[i];
            cliComproProd[idx][i] = true;
        }
    }

    // Acumuladores para el modulo de estadisticas.
    for (int c = 0; c < NUM_CAT; c++)
        gananciaCat[c] += catNeto[c]; // vendido por categoria sin ISV
    totalDescuentos += descTotal;
    totalISV += isvTotal;
    totalGeneral += totalPagar;
    usoPago[metodo - 1]++;

    // Puntos del cliente.
    cliPuntos[idx] += puntosCompra;

    // Arma la factura completa.
    recuperarNumeroFactura();
    ostringstream factura;
    factura << armarDocumento(idx, "FACTURA", fecha, numeroFactura, metodoTexto);
    factura << detallePago;
    factura << string(ANCHO, '-') << "\n";
    factura << "  PUNTOS GANADOS EN ESTA COMPRA : " << puntosCompra << "\n";
    factura << "  PUNTOS TOTALES DEL CLIENTE    : " << cliPuntos[idx] << "\n";
    factura << string(ANCHO, '=') << "\n";
    factura << centrar("GRACIAS POR SU COMPRA") << "\n";
    factura << string(ANCHO, '=') << "\n";

    cout << "\n\n"
         << factura.str();

    // Exporta la factura a un archivo de texto.
    string archivoTXT = generarNombreFactura(numeroFactura);
    ofstream archivo(archivoTXT);
    if (archivo.is_open())
    {
        archivo << factura.str();
        archivo.close();
        cout << "\nFactura exportada correctamente. Archivo: " << archivoTXT << "\n";
    }
    else
    {
        cout << "\nError al crear el archivo de la factura.\n";
    }

    numeroFactura++;
    limpiarCarrito();
}

// Muestra la prefactura y permite facturar o regresar.
// Retorna true si la compra fue facturada.
bool menuCarrito()
{
    limpiarPantalla();
    int metodo = seleccionarMetodoPago();
    if (metodo == 0)
        return false;

    string fecha = obtenerFecha();
    string metodoTexto = (metodo == 1) ? "Efectivo" : "Transferencia";

    while (true)
    {
        limpiarPantalla();
        calcularCarrito(clienteCompra);
        cout << armarDocumento(clienteCompra, "PREFACTURA", fecha, 0, metodoTexto);
        cout << "\n  1. Facturar\n";
        cout << "  2. Regresar\n";
        int opcion = pedirEntero("Seleccione una opcion: ", 1, 2);

        if (opcion == 1)
        {
            limpiarPantalla();
            facturar(metodo, fecha);
            return true;
        }
        return false;
    }
}

// ==================================================
// MODULO DE ESTADISTICAS
// ==================================================

void mostrarEstadisticas()
{
    titulo("MODULO DE ESTADISTICAS DEL DIA");
    cout << fixed << setprecision(2);

    // Producto mas vendido y menos vendido (por unidades).
    int mas = 0;
    for (int i = 1; i < NUM_PROD; i++)
    {
        if (vendidos[i] > vendidos[mas])
            mas = i;
    }
    int menos = -1; // Se excluyen los productos que no se vendieron.
    for (int i = 0; i < NUM_PROD; i++)
    {
        if (vendidos[i] > 0 && (menos == -1 || vendidos[i] < vendidos[menos]))
            menos = i;
    }

    if (vendidos[mas] == 0)
    {
        cout << "  1. Producto mas vendido     : (no hubo ventas)\n";
        cout << "  2. Producto menos vendido   : (no hubo ventas)\n";
    }
    else
    {
        cout << "  1. Producto mas vendido     : " << prodNombres[mas]
             << " (" << vendidos[mas] << " unidades)\n";
        cout << "  2. Producto menos vendido   : " << prodNombres[menos]
             << " (" << vendidos[menos] << " unidades)\n";
    }

    cout << "\n  3. Ganancia por categoria (sin ISV):\n";
    for (int c = 0; c < NUM_CAT; c++)
    {
        cout << "       " << left << setw(24) << nombreCat[c]
             << right << setw(12) << gananciaCat[c] << " Lps\n";
    }

    cout << "\n  4. Total descuentos aplicados : " << setw(12) << totalDescuentos << " Lps\n";
    cout << "  5. Total ISV recaudado        : " << setw(12) << totalISV << " Lps\n";
    cout << "  6. Total general vendido      : " << setw(12) << totalGeneral << " Lps\n";
    cout << "                                  " << setw(12) << totalGeneral / TASA_USD << " USD\n";

    cout << "\n  7. Metodo de pago mas utilizado: ";
    if (usoPago[0] == 0 && usoPago[1] == 0)
        cout << "(no hubo pagos)";
    else if (usoPago[0] > usoPago[1])
        cout << "Efectivo (" << usoPago[0] << " veces)";
    else if (usoPago[1] > usoPago[0])
        cout << "Transferencia (" << usoPago[1] << " veces)";
    else
        cout << "Empate (" << usoPago[0] << " veces cada uno)";
    cout << "\n";
    linea('=');
}

// Reporte: clientes que han comprado un producto (busqueda lineal).
void reporteClientesPorProducto()
{
    titulo("CLIENTES QUE HAN COMPRADO POR PRODUCTO");
    for (int i = 0; i < NUM_PROD; i++)
        cout << "  " << (i + 1) << ". " << prodNombres[i] << "\n";
    cout << "  0. Regresar\n";

    int codigo = pedirEntero("\nSeleccione un producto: ", 0, NUM_PROD);
    if (codigo == 0)
        return;
    int indice = buscarProductoBinario(codigo);

    cout << "\nProducto: " << prodNombres[indice] << "\n";
    cout << string(ANCHO, '-') << "\n";
    cout << left << setw(6) << "ID" << setw(32) << "Cliente"
         << setw(8) << "Edad" << setw(10) << "Genero" << "\n";
    cout << string(ANCHO, '-') << "\n";

    int contador = 0;
    for (int i = 0; i < totalClientes; i++)
    {
        if (cliComproProd[i][indice])
        {
            cout << left << setw(6) << (i + 1) << setw(32) << cliNombres[i]
                 << setw(8) << cliEdades[i] << setw(10) << cliGeneros[i] << "\n";
            contador++;
        }
    }
    if (contador == 0)
        cout << "Ningun cliente ha comprado este producto.\n";
    cout << string(ANCHO, '-') << "\n";
    cout << "Total de clientes: " << contador << "\n";
}

void menuReportes()
{
    while (true)
    {
        limpiarPantalla();
        titulo("MODULO DE REPORTES");
        cout << "  1. Estadisticas del dia\n";
        cout << "  2. Clientes que han comprado por producto\n";
        cout << "  3. Regresar al menu principal\n";
        linea('-');
        int opcion = pedirEntero("Seleccione una opcion: ", 1, 3);

        switch (opcion)
        {
        case 1:
            limpiarPantalla();
            mostrarEstadisticas();
            pausarPantalla();
            break;
        case 2:
            limpiarPantalla();
            reporteClientesPorProducto();
            pausarPantalla();
            break;
        case 3:
            return;
        }
    }
}

// ==================================================
// MODULO 3: COMPRAS
// ==================================================

// Muestra la lista de clientes ordenada y permite elegir uno
// o registrar un cliente nuevo. Retorna la posicion original
// del cliente, o -1 si el usuario regresa.
int seleccionarClienteCompra()
{
    limpiarPantalla();
    titulo("SELECCIONAR CLIENTE");
    vector<int> posiciones = mostrarClientes();
    cout << "\n" << (totalClientes + 1) << ". Registrar un cliente nuevo\n";
    cout << "0. Regresar\n";

    int opcion = pedirEntero("\nSeleccione una opcion: ", 0, totalClientes + 1);
    if (opcion == 0)
        return -1;
    if (opcion == totalClientes + 1)
    {
        limpiarPantalla();
        titulo("REGISTRAR CLIENTE");
        if (registrarCliente())
            return totalClientes - 1;
        pausarPantalla();
        return -1;
    }
    return posiciones[opcion - 1];
}

void menuCompras()
{
    limpiarPantalla();

    // Si no hay clientes, se registra uno antes de comprar.
    if (totalClientes == 0)
    {
        titulo("REGISTRAR CLIENTE");
        cout << "Debe registrar un cliente para comprar.\n";
        if (!registrarCliente())
        {
            pausarPantalla();
            return;
        }
        clienteCompra = totalClientes - 1;
        pausarPantalla();
    }
    else if (clienteCompra == -1)
    {
        clienteCompra = seleccionarClienteCompra();
        if (clienteCompra == -1)
            return;
    }

    while (true)
    {
        limpiarPantalla();
        titulo("MODULO DE COMPRAS");
        cout << "  Fecha   : " << obtenerFecha() << "\n";
        cout << "  Cliente : " << cliNombres[clienteCompra] << " ("
             << nombreTipo[cliTipos[clienteCompra] - 1] << ")\n";
        linea('-');
        cout << "  1. Agregar productos\n";
        cout << "  2. Eliminar productos\n";
        cout << "  3. Carrito de compra (prefactura y facturar)\n";
        cout << "  4. Regresar al menu principal\n";
        linea('-');
        int opcion = pedirEntero("Seleccione una opcion: ", 1, 4);

        switch (opcion)
        {
        case 1:
            limpiarPantalla();
            agregarAlCarrito();
            pausarPantalla();
            break;

        case 2:
            limpiarPantalla();
            eliminarDelCarrito();
            pausarPantalla();
            break;

        case 3:
            if (carritoProductos.empty())
            {
                cout << "\nEl carrito esta vacio.\n";
                pausarPantalla();
                break;
            }

            // Si la compra fue facturada, se pregunta por otro cliente.
            if (menuCarrito())
            {
                if (leerSiNo("\nDesea ingresar otro cliente? (S/N): "))
                {
                    limpiarPantalla();
                    titulo("REGISTRAR CLIENTE");
                    if (registrarCliente())
                        clienteCompra = totalClientes - 1;
                    else
                    {
                        clienteCompra = -1;
                        pausarPantalla();
                        return;
                    }
                    pausarPantalla();
                }
                else
                {
                    // Terminaron las ventas: se muestran las estadisticas.
                    limpiarPantalla();
                    mostrarEstadisticas();
                    clienteCompra = -1;
                    pausarPantalla();
                    return;
                }
            }
            break;

        case 4:
            // Si no hay productos en el carrito, se libera al cliente.
            if (carritoProductos.empty())
                clienteCompra = -1;
            return;
        }
    }
}

// ==================================================
// MENU PRINCIPAL
// ==================================================

int main()
{
    cout << fixed << setprecision(2);
    recuperarNumeroFactura();

    while (true)
    {
        limpiarPantalla();
        titulo("BIENVENIDO A PUMA MOTOR PARTS");
        cout << "  1. Clientes\n";
        cout << "  2. Inventario\n";
        cout << "  3. Comprar\n";
        cout << "  4. Reportes\n";
        cout << "  5. Salir\n";
        linea('-');
        int opcion = pedirEntero("Seleccione una opcion: ", 1, 5);

        switch (opcion)
        {
        case 1:
            menuClientes();
            break;
        case 2:
            limpiarPantalla();
            mostrarInventario();
            pausarPantalla();
            break;
        case 3:
            menuCompras();
            break;
        case 4:
            menuReportes();
            break;
        case 5:
            cout << "\nHasta luego!\n";
            return 0;
        }
    }
}
