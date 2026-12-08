// Universidad Autónoma de Honduras
// Proyecto #1 - PUMA SUPER-MARKET
// Programacion Basica 
// Seccion: 1900
// Licenciado : Heber De Jesus Aguilera Rivera 
// Alumna: Iris Izabela Solano Amador - 20231003826

#include <iostream> // Entrada y salida de datos (cin y cout)
#include <string>   // Manejo de textos (nombres de productos)
#include <iomanip>  // Formato de decimales y columnas de la factura
using namespace std;

// ===================== CONSTANTES =====================
const double TASA_CAMBIO = 24.5;   // 1 USD = 24.5 Lempiras
const double ISV_GENERAL = 0.15;   // 15% a todos los productos
const double ISV_LICOR   = 0.03;   // +3% adicional en licores (total 18%)

// ===================== FUNCIONES DE VALIDACION Y TEXTO (por valor) =====================

// Verifica con operadores logicos que los datos del cliente sean correctos
bool datosValidos(int tipoCliente, int edad, int dia) {
    return (tipoCliente >= 1 && tipoCliente <= 3) &&
           (edad >= 1 && edad <= 120) &&
           (dia >= 1 && dia <= 7);
}

// Convierte el numero de tipo de cliente a texto
string nombreCliente(int tipoCliente) {
    if (tipoCliente == 1) return "Estrella";
    else if (tipoCliente == 2) return "Regular";
    else return "Nuevo";
}

// Convierte el numero de dia a texto
string nombreDia(int dia) {
    if (dia == 1) return "Lunes";
    else if (dia == 2) return "Martes";
    else if (dia == 3) return "Miercoles";
    else if (dia == 4) return "Jueves";
    else if (dia == 5) return "Viernes";
    else if (dia == 6) return "Sabado";
    else return "Domingo";
}

// ===================== FUNCIONES DE ENTRADA =====================

// Lee los datos del cliente. Usa paso POR REFERENCIA (&) para devolver
// los tres valores a main() al mismo tiempo.
void leerCliente(int &tipoCliente, int &edad, int &dia) {
    cout << "\n--- DATOS DEL CLIENTE ---" << endl;
    cout << "Tipo de cliente (1=Estrella, 2=Regular, 3=Nuevo): ";
    cin >> tipoCliente;
    cout << "Edad del cliente: ";
    cin >> edad;
    cout << "Dia de la semana (1=Lunes, 2=Martes, 3=Miercoles, 4=Jueves,\n"
         << "                  5=Viernes, 6=Sabado, 7=Domingo): ";
    cin >> dia;
}

// Pide la cantidad de un producto (por valor). Si es negativa, se toma 0.
double pedirCantidad(string nombre, double precio, string unidad) {
    double cantidad;
    cout << nombre << " (L." << precio << " / " << unidad << ") - cantidad [0 = no lleva]: ";
    cin >> cantidad;
    if (cantidad < 0) {
        cout << "   Cantidad invalida, se toma 0." << endl;
        cantidad = 0;
    }
    return cantidad;
}

// ===================== FUNCIONES DE SUBTOTALES (por valor) =====================

// Subtotal del area de verduras: tomate L.10, repollo L.15, papas L.17
double subtotalVerduras(double tomate, double repollo, double papas) {
    return tomate * 10 + repollo * 15 + papas * 17;
}

// Subtotal del area de carnes: molida L.50, cerdo L.70, asar L.75
double subtotalCarnes(double molida, double cerdo, double asar) {
    return molida * 50 + cerdo * 70 + asar * 75;
}

// Subtotal del area de licores: cerveza nac. L.50, extr. L.80, vino L.200, vodka L.100
double subtotalLicores(double cervNac, double cervExt, double vino, double vodka) {
    return cervNac * 50 + cervExt * 80 + vino * 200 + vodka * 100;
}

// ===================== FUNCIONES DE DESCUENTOS (por valor) =====================
// Cada funcion devuelve el MONTO en lempiras de un descuento (0 si no aplica).

// Descuento segun tipo de cliente:
// Estrella 4% en carnes y verduras, Regular 3% en carnes, Nuevo 2% en licores
double descuentoCliente(int tipoCliente, double subVer, double subCar, double subLic) {
    if (tipoCliente == 1) return (subVer + subCar) * 0.04;
    else if (tipoCliente == 2) return subCar * 0.03;
    else if (tipoCliente == 3) return subLic * 0.02;
    else return 0;
}

// Parte del descuento de cliente que corresponde a licores (solo cliente Nuevo)
// Se necesita para calcular el impuesto adicional de licores
double descuentoClienteLicores(int tipoCliente, double subLic) {
    if (tipoCliente == 3) return subLic * 0.02;
    else return 0;
}

// Descuento del 50% al SEGUNDO producto de carnes que el cliente compre.
// "Primer producto" = el primero de la lista (4, 5, 6) con cantidad mayor a 0.
double descuentoSegundaCarne(double molida, double cerdo, double asar) {
    if (molida > 0 && cerdo > 0) return cerdo * 70 * 0.50;    // 2do = cerdo
    else if (molida > 0 && asar > 0) return asar * 75 * 0.50;  // 2do = asar
    else if (cerdo > 0 && asar > 0) return asar * 75 * 0.50;   // 2do = asar
    else return 0;
}

// Descuento de L.10 por cada six-pack (6 cervezas) completo
double descuentoSixPack(double cervNac, double cervExt) {
    int sixPacks = (int)(cervNac / 6) + (int)(cervExt / 6);
    return sixPacks * 10;
}

// Descuento adicional del 3% los lunes o miercoles (sobre la base ya descontada)
double descuentoDia(int dia, double base) {
    if (dia == 1 || dia == 3) return base * 0.03;
    else return 0;
}

// Descuento adicional del 10% los viernes para tercera edad (65+ anios)
double descuentoTerceraEdad(int dia, int edad, double base) {
    if (dia == 5 && edad >= 65) return base * 0.10;
    else return 0;
}

// Porcentaje total de los descuentos adicionales (dia + tercera edad)
double porcentajeAdicional(int dia, int edad) {
    double porcentaje = 0;
    if (dia == 1 || dia == 3)   porcentaje += 0.03;
    if (dia == 5 && edad >= 65) porcentaje += 0.10;
    return porcentaje;
}

// ===================== CALCULO DE IMPUESTOS (por referencia) =====================
// Devuelve por REFERENCIA el ISV general (15%) y el ISV adicional de licores (3%).
// baseNeta = total despues de todos los descuentos
// netoLicores = parte de licores despues de todos los descuentos
void calcularImpuestos(double baseNeta, double netoLicores,
                       double &isvGeneral, double &isvLicores) {
    isvGeneral = baseNeta * ISV_GENERAL;   // 15% a todo
    isvLicores = netoLicores * ISV_LICOR;  // +3% solo licores
}

// ===================== FUNCIONES DE IMPRESION =====================

// Imprime el encabezado de la prefactura o de la factura
void imprimirEncabezado(string titulo, int tipoCliente, int edad, int dia) {
    cout << "\n==========================================================" << endl;
    cout << "                    PUMA SUPER-MARKET" << endl;
    cout << "                       " << titulo << endl;
    cout << "==========================================================" << endl;
    cout << "Tipo de cliente: " << nombreCliente(tipoCliente) << endl;
    cout << "Edad: " << edad << endl;
    cout << "Dia de compra: " << nombreDia(dia) << endl;
    cout << "----------------------------------------------------------" << endl;
}

// Imprime una linea del carrito solo si el cliente compro ese producto
void imprimirLinea(string nombre, double cantidad, double precio) {
    if (cantidad > 0) {
        cout << left << setw(20) << nombre
             << setw(10) << cantidad
             << setw(12) << precio
             << setw(12) << cantidad * precio << endl;
    }
}

// Imprime la tabla de productos (carrito de compra)
void imprimirCarrito(double tomate, double repollo, double papas,
                     double molida, double cerdo, double asar,
                     double cervNac, double cervExt, double vino, double vodka) {
    cout << left << setw(20) << "Producto"
         << setw(10) << "Cantidad"
         << setw(12) << "Precio L."
         << setw(12) << "Subtotal L." << endl;
    cout << "----------------------------------------------------------" << endl;
    imprimirLinea("Tomate", tomate, 10);
    imprimirLinea("Repollo", repollo, 15);
    imprimirLinea("Papas", papas, 17);
    imprimirLinea("Carne molida", molida, 50);
    imprimirLinea("Carne de cerdo", cerdo, 70);
    imprimirLinea("Carne para asar", asar, 75);
    imprimirLinea("Cerveza Nacional", cervNac, 50);
    imprimirLinea("Cerveza Extranjera", cervExt, 80);
    imprimirLinea("Vino", vino, 200);
    imprimirLinea("Vodka", vodka, 100);
    cout << "----------------------------------------------------------" << endl;
}

// Imprime una linea de descuento solo si el monto es mayor a 0 (si aplica)
void imprimirDescuento(string nombre, double monto) {
    if (monto > 0) {
        cout << left << setw(40) << nombre << "L. " << monto << endl;
    }
}

// Imprime una linea de subtotal por area solo si el area tiene compras
void imprimirSubtotalArea(string nombre, double monto) {
    if (monto > 0) {
        cout << left << setw(30) << nombre << "L. " << monto << endl;
    }
}

// Imprime subtotales, descuentos aplicados, impuestos y totales
void imprimirResumen(double subVer, double subCar, double subLic, double subtotal,
                     double dCliente, double dSegunda, double dSix,
                     double dDia, double dEdad, double descuentos,
                     double baseNeta, double isvGeneral, double isvLicores,
                     double totalLempiras, double totalDolares) {

    // Subtotales por area
    imprimirSubtotalArea("Subtotal verduras:", subVer);
    imprimirSubtotalArea("Subtotal carnes:", subCar);
    imprimirSubtotalArea("Subtotal licores:", subLic);
    cout << left << setw(30) << "SUBTOTAL:" << "L. " << subtotal << endl;

    // Descuentos: solo se muestran los que aplican
    if (descuentos > 0) {
        cout << "\nDESCUENTOS APLICADOS" << endl;
        imprimirDescuento("Descuento por tipo de cliente", dCliente);
        imprimirDescuento("Segundo producto de carnes (50%)", dSegunda);
        imprimirDescuento("Six-pack de cerveza (L.10 c/u)", dSix);
        imprimirDescuento("Descuento lunes/miercoles (3%)", dDia);
        imprimirDescuento("Descuento tercera edad viernes (10%)", dEdad);
    }
    cout << "----------------------------------------------------------" << endl;
    cout << left << setw(30) << "Total descuentos:" << "L. " << descuentos << endl;
    cout << left << setw(30) << "Subtotal gravado:" << "L. " << baseNeta << endl;

    // Impuestos
    cout << left << setw(30) << "ISV general (15%):" << "L. " << isvGeneral << endl;
    if (isvLicores > 0) {
        cout << left << setw(30) << "ISV adicional licores (3%):" << "L. " << isvLicores << endl;
    }
    cout << left << setw(30) << "Total impuestos:" << "L. " << (isvGeneral + isvLicores) << endl;
    cout << "----------------------------------------------------------" << endl;

    // Totales
    cout << left << setw(30) << "TOTAL A PAGAR (L):" << "L. " << totalLempiras << endl;
    cout << left << setw(30) << "TOTAL EN DOLARES:" << "$  " << totalDolares << endl;
    cout << "==========================================================" << endl;
}

// ===================== PROGRAMA PRINCIPAL =====================
int main() {
    int tipoCliente = 0, edad = 0, dia = 0;

    // Cantidades de cada producto (0 = no lo compra)
    double tomate = 0, repollo = 0, papas = 0;
    double molida = 0, cerdo = 0, asar = 0;
    double cervNac = 0, cervExt = 0, vino = 0, vodka = 0;

    cout << fixed << setprecision(2);
    cout << "****************************************************" << endl;
    cout << "           BIENVENIDOS A PUMA SUPER-MARKET" << endl;
    cout << "****************************************************" << endl;

    // ---- Datos del cliente (por referencia) ----
    leerCliente(tipoCliente, edad, dia);

    // Si los datos no son validos, se termina el programa
    if (!datosValidos(tipoCliente, edad, dia)) {
        cout << "\nDatos invalidos. Ejecute el programa nuevamente." << endl;
        return 0;
    }

    // ---- Area de VERDURAS ----
    cout << "\n--- AREA DE VERDURAS (libras) ---" << endl;
    tomate  = pedirCantidad("1. Tomate", 10, "libra");
    repollo = pedirCantidad("2. Repollo", 15, "libra");
    papas   = pedirCantidad("3. Papas", 17, "libra");

    // ---- Area de CARNES ----
    cout << "\n--- AREA DE CARNES (libras) ---" << endl;
    molida = pedirCantidad("4. Carne molida", 50, "libra");
    cerdo  = pedirCantidad("5. Carne de cerdo", 70, "libra");
    asar   = pedirCantidad("6. Carne para asar", 75, "libra");

    // ---- Area de LICORES (prohibido para menores de 18) ----
    if (edad >= 18) {
        cout << "\n--- AREA DE LICORES (unidades / botellas) ---" << endl;
        cervNac = pedirCantidad("7. Cerveza Nacional", 50, "unidad");
        cervExt = pedirCantidad("8. Cerveza Extranjera", 80, "unidad");
        vino    = pedirCantidad("9. Vino", 200, "botella");
        vodka   = pedirCantidad("10. Vodka", 100, "botella");
    } else {
        cout << "\nProhibido vender licores a menores de 18 anios." << endl;
    }

    // ---- Subtotales por area ----
    double subVer = subtotalVerduras(tomate, repollo, papas);
    double subCar = subtotalCarnes(molida, cerdo, asar);
    double subLic = subtotalLicores(cervNac, cervExt, vino, vodka);
    double subtotal = subVer + subCar + subLic;

    // Si el carrito esta vacio no hay nada que facturar
    if (subtotal == 0) {
        cout << "\nEl carrito esta vacio. No se compro ningun producto." << endl;
        return 0;
    }

    // ---- Descuentos (cada funcion devuelve un monto) ----
    double dCliente = descuentoCliente(tipoCliente, subVer, subCar, subLic);
    double dSegunda = descuentoSegundaCarne(molida, cerdo, asar);
    double dSix     = descuentoSixPack(cervNac, cervExt);

    // Base despues de los descuentos de cliente y de producto
    double base = subtotal - dCliente - dSegunda - dSix;

    // Descuentos adicionales (dia y tercera edad) sobre esa base
    double dDia  = descuentoDia(dia, base);
    double dEdad = descuentoTerceraEdad(dia, edad, base);

    double descuentos = dCliente + dSegunda + dSix + dDia + dEdad;
    double baseNeta = subtotal - descuentos;   // subtotal gravado

    // ---- Neto de licores (para el 3% adicional de licores) ----
    double netoLicores = (subLic - descuentoClienteLicores(tipoCliente, subLic) - dSix)
                         * (1 - porcentajeAdicional(dia, edad));

    // ---- Impuestos (por referencia) ----
    double isvGeneral = 0, isvLicores = 0;
    calcularImpuestos(baseNeta, netoLicores, isvGeneral, isvLicores);

    double totalLempiras = baseNeta + isvGeneral + isvLicores;
    double totalDolares  = totalLempiras / TASA_CAMBIO;

    // ---- CARRITO DE COMPRA + PREFACTURA ----
    imprimirEncabezado("PREFACTURA", tipoCliente, edad, dia);
    imprimirCarrito(tomate, repollo, papas, molida, cerdo, asar,
                    cervNac, cervExt, vino, vodka);
    imprimirResumen(subVer, subCar, subLic, subtotal,
                    dCliente, dSegunda, dSix, dDia, dEdad, descuentos,
                    baseNeta, isvGeneral, isvLicores,
                    totalLempiras, totalDolares);

    // ---- Confirmar la compra ----
    int opcion;
    cout << "\n1. Facturar" << endl;
    cout << "2. Cancelar compra" << endl;
    cout << "Seleccione una opcion: ";
    cin >> opcion;

    if (opcion == 1) {
        // ---- FACTURA DEFINITIVA ----
        imprimirEncabezado("FACTURA", tipoCliente, edad, dia);
        imprimirCarrito(tomate, repollo, papas, molida, cerdo, asar,
                        cervNac, cervExt, vino, vodka);
        imprimirResumen(subVer, subCar, subLic, subtotal,
                        dCliente, dSegunda, dSix, dDia, dEdad, descuentos,
                        baseNeta, isvGeneral, isvLicores,
                        totalLempiras, totalDolares);
        cout << "                  GRACIAS POR SU COMPRA" << endl;
        cout << "==========================================================" << endl;
    } else if (opcion == 2) {
        cout << "\nCompra cancelada. Hasta pronto." << endl;
    } else {
        cout << "\nOpcion no valida. Compra cancelada." << endl;
    }

    return 0;
}