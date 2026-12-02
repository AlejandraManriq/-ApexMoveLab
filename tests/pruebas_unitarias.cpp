#include <cmath>
#include <functional>
#include <algorithm>
#include <random>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "ListaMediciones.h"
#include "Reglas.h"

using namespace std;

struct Caso {
    string id;
    string tipo;
    string nombre;
    string datos;
    string esperado;
    function<string()> ejecutar;
};

void exigir(bool condicion, const string& mensaje) {
    if (!condicion) throw runtime_error(mensaje);
}

bool cerca(double a, double b, double tolerancia = 0.000001) {
    return fabs(a - b) <= tolerancia;
}

string numero(double valor, int decimales = 2) {
    ostringstream salida;
    salida << fixed << setprecision(decimales) << valor;
    return salida.str();
}

string capturar(const function<void()>& f) {
    ostringstream salida;
    streambuf* anterior = cout.rdbuf(salida.rdbuf());
    try { f(); } catch (...) { cout.rdbuf(anterior); throw; }
    cout.rdbuf(anterior);
    return salida.str();
}

bool contiene(const string& salida, const string& texto) {
    return salida.find(texto) != string::npos;
}

string registrar(ListaMediciones& lista, const string& categoria="1RES", double tiempo=12.0,
                const string& etiqueta="Recorrido de prueba", const string& observacion="Normal") {
    int id = lista.insertarMedicion(etiqueta, categoria, tiempo, observacion);
    return to_string(id);
}

void cargarSeis(ListaMediciones& lista) {
    exigir(lista.cargarDatosDemostracion(), "No se cargaron los datos");
}

int main() {
    vector<Caso> casos;
    auto agregar = [&](string id, string tipo, string nombre, string datos, string esperado,
                      function<string()> fn) {
        casos.push_back({id,tipo,nombre,datos,esperado,fn});
    };

    agregar("F01","Funcionamiento","Registrar recorrido","1RES;12 min;lista vacia","ID 101 y recorrido guardado",[] {
        Reglas r; ListaMediciones l(r); int id = l.insertarMedicion("Residencial", "1RES", 12, "Normal");
        exigir(id == 101 && l.obtenerCantidad() == 1 && l.existeIdentificador(101),"Registro fallido");
        return "ID="+to_string(id)+";cantidad="+to_string(l.obtenerCantidad());
    });
    agregar("F02","Funcionamiento","Buscar recorrido","ID 101 existente","Se devuelven los datos",[] {
        Reglas r; ListaMediciones l(r); registrar(l);
        auto m=l.buscarPorIdentificador(101);
        exigir(m && m->getEtiqueta()=="Recorrido de prueba" && cerca(m->getValorMedido(),12),"Datos incorrectos");
        return "ID="+to_string(m->getIdentificador())+";tiempo="+numero(m->getValorMedido());
    });
    agregar("F03","Funcionamiento","Buscar ID inexistente","ID 999","nullptr y mensaje de no existe",[] {
        Reglas r; ListaMediciones l(r); registrar(l);
        auto mensaje=capturar([&]{l.mostrarMedicion(999);});
        exigir(l.buscarPorIdentificador(999)==nullptr && contiene(mensaje,"No existe"),"No se detecto ID inexistente");
        return "nullptr y mensaje visible";
    });
    agregar("F04","Funcionamiento","Modificar recorrido","ID 101;tiempo 18","ID 101 conservado;tiempo 18",[] {
        Reglas r; ListaMediciones l(r); registrar(l);
        exigir(l.modificarMedicion(101,"Modificado","2COM",18,"Cambio"),"No modifico");
        const auto* m=l.buscarPorIdentificador(101);
        exigir(m && m->getIdentificador()==101 && cerca(m->getValorMedido(),18) && m->getCategoria()=="2COM","Cambio incorrecto");
        return "ID=101;tiempo="+numero(m->getValorMedido());
    });
    agregar("F05","Funcionamiento","Eliminar recorrido","Eliminar ID 101","Sin registro y cantidad 0",[] {
        Reglas r; ListaMediciones l(r); registrar(l);
        exigir(l.eliminarMedicion(101) && l.estaVacia() && l.obtenerCantidad()==0,"No elimino");
        return "cantidad=0;vacia=si";
    });
    agregar("F06","Funcionamiento","Mostrar recorridos","IDs 101 y 102","Aparecen ambos",[] {
        Reglas r; ListaMediciones l(r); registrar(l); registrar(l,"2COM",20,"Comercial");
        string s=capturar([&]{l.mostrarTodasLasMediciones();});
        exigir(contiene(s,"Recorrido de prueba") && contiene(s,"Comercial") && contiene(s,"102"),"Faltan mediciones");
        return "Se visualizaron IDs 101 y 102";
    });
    agregar("F07","Funcionamiento","Filtrar por categoria","1RES:101;2COM:102","Solo ID 102 al filtrar 2COM",[] {
        Reglas r; ListaMediciones l(r); registrar(l); registrar(l,"2COM",20,"Comercial");
        string s=capturar([&]{l.mostrarMedicionesPorCategoria("2COM");});
        exigir(contiene(s,"Comercial") && !contiene(s,"Recorrido de prueba"),"Filtro incorrecto");
        return "Solo aparece Comercial";
    });
    agregar("F08","Funcionamiento","Cargar datos de demostracion","Lista vacia","6 mediciones 101 a 106",[] {
        Reglas r; ListaMediciones l(r); cargarSeis(l);
        exigir(l.obtenerCantidad()==6 && l.obtenerSiguienteId()==107,"Carga incompleta");
        exigir(l.buscarPorIdentificador(101) && l.buscarPorIdentificador(106),"IDs ausentes");
        return "cantidad=6;IDs=101..106";
    });
    agregar("F09","Funcionamiento","Registrar despues de eliminar","Registrar 101;eliminar;registrar","Siguiente ID 102",[] {
        Reglas r; ListaMediciones l(r); registrar(l); l.eliminarMedicion(101);
        int id=l.insertarMedicion("Segundo","1RES",10,"");
        exigir(id==102 && l.obtenerCantidad()==1,"ID reutilizado");
        return "ID="+to_string(id);
    });

    agregar("V01","Validacion","Tiempo negativo","-5 min","Rechazado",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",-5,"");
        exigir(id==-1 && l.estaVacia(),"Acepto -5"); return "rechazado";
    });
    agregar("V02","Validacion","Tiempo igual a cero","0 min","Rechazado",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",0,"");
        exigir(id==-1 && l.estaVacia(),"Acepto 0"); return "rechazado";
    });
    agregar("V03","Validacion","Tiempo mayor al permitido","121 min","Rechazado",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",121,"");
        exigir(id==-1 && l.estaVacia(),"Acepto 121"); return "rechazado";
    });
    agregar("V04","Validacion","Tiempo minimo","1 min","Aceptado",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",1,"");
        exigir(id==101,"Rechazo 1"); return "ID 101;tiempo=1";
    });
    agregar("V05","Validacion","Tiempo maximo","120 min","Aceptado",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",120,"");
        exigir(id==101,"Rechazo 120"); return "ID 101;tiempo=120";
    });
    agregar("V06","Validacion","Tiempo decimal","12.5 min","Aceptado",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",12.5,"");
        exigir(id==101 && cerca(l.buscarPorIdentificador(id)->getValorMedido(),12.5),"Rechazo decimal");
        return "tiempo=12.50";
    });
    agregar("V07","Validacion","Categoria invalida","codigo 4","Rechazado",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","4",12,"");
        exigir(id==-1 && l.estaVacia(),"Acepto categoria 4"); return "rechazado";
    });
    agregar("V08","Validacion","Etiqueta vacia","etiqueta vacia","Rechazada",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("","1RES",12,"");
        exigir(id==-1,"Acepto vacia"); return "rechazada";
    });
    agregar("V09","Validacion","Etiqueta muy larga","41 caracteres","Rechazada",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion(string(41,'x'),"1RES",12,"");
        exigir(id==-1,"Acepto 41 caracteres"); return "rechazada";
    });
    agregar("V10","Validacion","Observacion muy larga","101 caracteres","Rechazada",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",12,string(101,'x'));
        exigir(id==-1,"Acepto 101 caracteres"); return "rechazada";
    });
    agregar("V11","Validacion","Observacion vacia","observacion vacia","Aceptada",[] {
        Reglas r; ListaMediciones l(r); int id=l.insertarMedicion("X","1RES",12,"");
        exigir(id==101,"Rechazo observacion vacia"); return "ID 101;observacion vacia";
    });
    agregar("V12","Validacion","Clasificacion limite inferior","8 min","Esperado",[] {
        Reglas r; exigir(r.clasificarNivel(8)=="esperado","8 mal clasificado");
        return r.clasificarNivel(8);
    });
    agregar("V13","Validacion","Clasificacion limite superior","20 min","Esperado",[] {
        Reglas r; exigir(r.clasificarNivel(20)=="esperado","20 mal clasificado");
        return r.clasificarNivel(20);
    });

    agregar("E01","Estadistica","Estadisticas generales","6;8;20;24;12;14","n6;media14;mediana13;desv6.32;bajo1;esperado4;alto1",[] {
        Reglas r; ListaMediciones l(r); cargarSeis(l);
        exigir(l.contarMediciones("Todas")==6 && cerca(l.calcularMedia("Todas"),14)
          && cerca(l.calcularMediana("Todas"),13) && cerca(l.calcularMinimo("Todas"),6)
          && cerca(l.calcularMaximo("Todas"),24)
          && cerca(l.calcularDesviacionEstandarPoblacional("Todas"),sqrt(40.0))
          && l.contarMedicionesBajas("Todas")==1 && l.contarMedicionesEsperadas("Todas")==4
          && l.contarMedicionesAltas("Todas")==1, "Estadisticas generales incorrectas");
        exigir(cerca(l.calcularPorcentaje(1,6),100.0/6.0)
               && cerca(l.calcularPorcentaje(4,6),400.0/6.0),"Porcentajes incorrectos");
        return "n=6;media=14;mediana=13;desv="+numero(sqrt(40.0))+";1/4/1";
    });
    agregar("E02","Estadistica","Estadisticas residenciales","6;8","n2;media7;mediana7;desv1;bajo1;esperado1",[] {
        Reglas r; ListaMediciones l(r); cargarSeis(l);
        exigir(l.contarMediciones("1RES")==2 && cerca(l.calcularMedia("1RES"),7)
          && cerca(l.calcularMediana("1RES"),7) && cerca(l.calcularDesviacionEstandarPoblacional("1RES"),1)
          && cerca(l.calcularMinimo("1RES"),6) && cerca(l.calcularMaximo("1RES"),8)
          && l.contarMedicionesBajas("1RES")==1 && l.contarMedicionesEsperadas("1RES")==1
          && l.contarMedicionesAltas("1RES")==0,"Residencial incorrecto");
        return "n=2;media=7;mediana=7;desv=1;1/1/0";
    });
    agregar("E03","Estadistica","Estadisticas comerciales","20;24","n2;media22;mediana22;desv2;esperado1;alto1",[] {
        Reglas r; ListaMediciones l(r); cargarSeis(l);
        exigir(l.contarMediciones("2COM")==2 && cerca(l.calcularMedia("2COM"),22)
          && cerca(l.calcularMediana("2COM"),22) && cerca(l.calcularDesviacionEstandarPoblacional("2COM"),2)
          && cerca(l.calcularMinimo("2COM"),20) && cerca(l.calcularMaximo("2COM"),24)
          && l.contarMedicionesBajas("2COM")==0 && l.contarMedicionesEsperadas("2COM")==1
          && l.contarMedicionesAltas("2COM")==1,"Comercial incorrecto");
        return "n=2;media=22;mediana=22;desv=2;0/1/1";
    });
    agregar("E04","Estadistica","Estadisticas universitarias","12;14","n2;media13;mediana13;desv1;esperado2",[] {
        Reglas r; ListaMediciones l(r); cargarSeis(l);
        exigir(l.contarMediciones("3UNI")==2 && cerca(l.calcularMedia("3UNI"),13)
          && cerca(l.calcularMediana("3UNI"),13) && cerca(l.calcularDesviacionEstandarPoblacional("3UNI"),1)
          && cerca(l.calcularMinimo("3UNI"),12) && cerca(l.calcularMaximo("3UNI"),14)
          && l.contarMedicionesBajas("3UNI")==0 && l.contarMedicionesEsperadas("3UNI")==2
          && l.contarMedicionesAltas("3UNI")==0,"Universitaria incorrecto");
        return "n=2;media=13;mediana=13;desv=1;0/2/0";
    });
    agregar("E05","Estadistica","Estadisticas sin registros","Lista vacia","Mensaje sin division por cero",[] {
        Reglas r; ListaMediciones l(r);
        string salida=capturar([&]{l.generarReporteEstadistico("Todas");});
        exigir(contiene(salida,"No existen mediciones") && !contiene(salida,"Media:"),"No manejo lista vacia");
        return "mensaje sin calcular media";
    });

    agregar("A01","Adicional","Mediana con tres datos","2;3;100","3",[] {
        Reglas r; ListaMediciones l(r); registrar(l,"1RES",2); registrar(l,"1RES",3); registrar(l,"1RES",100);
        exigir(cerca(l.calcularMediana("1RES"),3),"Mediana impar incorrecta");
        return numero(l.calcularMediana("1RES"));
    });
    agregar("A02","Adicional","Mediana con repetidos","5;5;12;12","8.5",[] {
        Reglas r; ListaMediciones l(r);
        registrar(l,"1RES",5); registrar(l,"1RES",5); registrar(l,"1RES",12); registrar(l,"1RES",12);
        exigir(cerca(l.calcularMediana("1RES"),8.5),"Mediana duplicados incorrecta");
        return numero(l.calcularMediana("1RES"));
    });
    agregar("A03","Adicional","Categoria con un dato","1RES=14","media/mediana14;desv0",[] {
        Reglas r; ListaMediciones l(r); registrar(l,"1RES",14);
        exigir(cerca(l.calcularMediana("1RES"),14) && cerca(l.calcularDesviacionEstandarPoblacional("1RES"),0),"Dato unico incorrecto");
        return "mediana=14;desv=0";
    });
    agregar("A04","Adicional","Categoria sin mediciones","Solo 1RES;consultar 2COM","Sin datos categoria",[] {
        Reglas r; ListaMediciones l(r); registrar(l);
        string s=capturar([&]{l.generarReporteEstadistico("2COM");});
        exigir(contiene(s,"No existen mediciones") && l.contarMediciones("2COM")==0,"Filtro vacio incorrecto");
        return "sin mediciones 2COM";
    });
    agregar("A05","Adicional","ID despues de limpiar","insertar 101;limpiar;insertar","102",[] {
        Reglas r; ListaMediciones l(r); registrar(l); l.limpiar();
        exigir(l.insertarMedicion("Segundo","1RES",10,"")==102,"ID reiniciado tras limpiar");
        return "ID=102";
    });
    agregar("A06","Adicional","Modificacion invalida sin cambios","Modificar 101 con 121 min","No modifica nada",[] {
        Reglas r; ListaMediciones l(r); registrar(l);
        exigir(!l.modificarMedicion(101,"Nueva","2COM",121,""),"Modificacion invalida aceptada");
        auto* m=l.buscarPorIdentificador(101);
        exigir(m && m->getCategoria()=="1RES" && cerca(m->getValorMedido(),12),"Cambio parcial");
        return "valor inicial intacto";
    });
    agregar("A07","Adicional","ID no avanza con insercion invalida","121 min;despues 10 min","Primer valido obtiene 101",[] {
        Reglas r; ListaMediciones l(r);
        int invalido=l.insertarMedicion("X","1RES",121,"");
        int valido=l.insertarMedicion("Y","1RES",10,"");
        exigir(invalido==-1 && valido==101,"ID consumido indebidamente");
        return "invalido=-1;valido=101";
    });
    agregar("A08","Adicional","Eliminar cabeza medio cola","4 nodos;eliminar 101,103,104","Solo 102 enlazado",[] {
        Reglas r; ListaMediciones l(r);
        for(int i=0;i<4;i++) registrar(l,"1RES",10+i);
        exigir(l.eliminarMedicion(101) && l.eliminarMedicion(103) && l.eliminarMedicion(104),"Eliminacion fallida");
        exigir(l.obtenerCantidad()==1 && l.existeIdentificador(102) && !l.existeIdentificador(103),"Enlaces incorrectos");
        return "solo ID 102";
    });
    agregar("A09","Adicional","Demo no se duplica","Cargar dos veces","Segunda carga rechazada",[] {
        Reglas r; ListaMediciones l(r); cargarSeis(l);
        exigir(!l.cargarDatosDemostracion() && l.obtenerCantidad()==6,"Duplico demo");
        return "6 registros;segunda carga rechazada";
    });
    agregar("A10","Adicional","Demo no borra registros","Existe ID 101; intentar demo","Lista intacta",[] {
        Reglas r; ListaMediciones l(r); registrar(l,"1RES",10,"Original");
        exigir(!l.cargarDatosDemostracion() && l.obtenerCantidad()==1,"Reemplazo registro");
        exigir(l.buscarPorIdentificador(101)->getEtiqueta()=="Original","Registro alterado");
        return "ID 101 original intacto";
    });
    agregar("A11","Adicional","NaN rechazado","valor NaN","Invalido",[] {
        Reglas r; ListaMediciones l(r);
        exigir(l.insertarMedicion("X","1RES",numeric_limits<double>::quiet_NaN(),"")==-1,"Acepto NaN");
        return "rechazado";
    });
    agregar("A12","Adicional","Infinito rechazado","valor +infinito","Invalido",[] {
        Reglas r; ListaMediciones l(r);
        exigir(l.insertarMedicion("X","1RES",numeric_limits<double>::infinity(),"")==-1,"Acepto infinito");
        return "rechazado";
    });
    agregar("A13","Adicional","Umbrales cercanos","7.9999;8;20;20.0001","bajo;esperado;esperado;alto",[] {
        Reglas r;
        exigir(r.clasificarNivel(7.9999)=="bajo" && r.clasificarNivel(8)=="esperado"
          && r.clasificarNivel(20)=="esperado" && r.clasificarNivel(20.0001)=="alto","Limites incorrectos");
        return "bajo/esperado/esperado/alto";
    });
    agregar("A14","Adicional","Repetidos en mediana filtrada","1RES:6,6,8;2COM:100","mediana 1RES=6",[] {
        Reglas r; ListaMediciones l(r); registrar(l,"1RES",6); registrar(l,"1RES",6);
        registrar(l,"1RES",8); registrar(l,"2COM",100);
        exigir(cerca(l.calcularMediana("1RES"),6),"Mediana filtrada incorrecta");
        return "6.00";
    });
    agregar("A15","Adicional","Porcentajes exactos","3 bajos;0 esperados","100 por ciento",[] {
        Reglas r; ListaMediciones l(r);
        registrar(l,"1RES",2); registrar(l,"1RES",3); registrar(l,"1RES",4);
        exigir(l.contarMedicionesBajas("Todas")==3 && cerca(l.calcularPorcentaje(3,3),100),"Porcentaje 100 incorrecto");
        return "100.00%";
    });
    agregar("A16","Adicional","Lista de 100 registros","100 valores alternos 2 y 120","media y mediana 61",[] {
        Reglas r; ListaMediciones l(r);
        for(int i=0;i<100;i++) registrar(l,"1RES",i%2==0?2:120);
        exigir(l.obtenerCantidad()==100 && cerca(l.calcularMedia("Todas"),61)
          && cerca(l.calcularMediana("Todas"),61),"Escala incorrecta");
        return "n=100;media=61;mediana=61";
    });
    agregar("A17","Adicional","Eliminar ID inexistente","Lista con 101;eliminar 999","Sin alteracion",[] {
        Reglas r; ListaMediciones l(r); registrar(l);
        exigir(!l.eliminarMedicion(999) && l.obtenerCantidad()==1,"Alteracion inesperada");
        return "cantidad=1";
    });
    agregar("A18","Adicional","Busquedas vacias","Lista vacia;ID 101","nullptr",[] {
        Reglas r; ListaMediciones l(r);
        exigir(l.buscarPorIdentificador(101)==nullptr && !l.existeIdentificador(101),"Hallazgo fantasma");
        return "nullptr";
    });

    agregar("A19","Adicional","Mediana aleatoria contrastada","80 conjuntos de datos","Coincide con ordenacion de referencia",[] {
        Reglas r;
        mt19937 generador(4255);
        uniform_int_distribution<int> nDist(1, 25);
        uniform_int_distribution<int> valorDist(1, 120);
        for (int repeticion=0; repeticion<80; ++repeticion) {
            ListaMediciones l(r);
            vector<double> referencia;
            int n=nDist(generador);
            for(int j=0;j<n;++j) {
                double valor=static_cast<double>(valorDist(generador));
                int id=l.insertarMedicion("X","1RES",valor,"");
                exigir(id>0,"Falló insercion aleatoria");
                referencia.push_back(valor);
            }
            sort(referencia.begin(),referencia.end());
            double esperada=n%2==1 ? referencia[n/2] : (referencia[n/2-1]+referencia[n/2])/2.0;
            exigir(cerca(l.calcularMediana("1RES"),esperada),"Mediana aleatoria incorrecta");
        }
        return "80 grupos correctos";
    });
    agregar("A20","Adicional","Limites de texto UTF-8","40 y 41 caracteres acentuados","40 si;41 no",[] {
        Reglas r;
        string acento = "á";
        string cuarenta, cuarentayuno;
        for (int i=0;i<40;++i) cuarenta += acento;
        cuarentayuno = cuarenta + acento;
        exigir(r.esEtiquetaValida(cuarenta) && !r.esEtiquetaValida(cuarentayuno),
               "Longitud de caracteres UTF-8 incorrecta");
        return "40 aceptados;41 rechazados";
    });

    agregar("A21","Adicional","Etiqueta con solo espacios","etiqueta con espacios y tabuladores","Rechazada sin consumir ID",[] {
        Reglas r; ListaMediciones l(r);
        exigir(!r.esEtiquetaValida("   \t  "), "Reglas acepto etiqueta sin texto");
        int rechazado=l.insertarMedicion("   \t  ","1RES",12,"");
        int aceptado=l.insertarMedicion("Etiqueta valida","1RES",12,"");
        exigir(rechazado == -1 && aceptado == 101 && l.obtenerCantidad()==1,
               "La etiqueta vacia altero la lista o el ID");
        return "Rechazada;primer ID valido=101";
    });
    agregar("A22","Adicional","Alineacion de etiqueta de 40 caracteres","Etiqueta de 40 letras","Categoria en columna separada",[] {
        Reglas r; ListaMediciones l(r);
        string etiqueta(40, 'L');
        exigir(l.insertarMedicion(etiqueta,"1RES",12,"")==101,"No registro etiqueta de 40");
        string salida=capturar([&]{l.mostrarTodasLasMediciones();});
        exigir(contiene(salida, etiqueta + "  Residencial (1RES)"),
               "Etiqueta de 40 caracteres se junto a la categoria");
        return "Etiqueta de 40;dos espacios antes de categoria";
    });

    bool exito = true;
    for (const auto& caso : casos) {
        string obtenido;
        string estado = "PASS";
        try {
            obtenido = caso.ejecutar();
        } catch (const exception& e) {
            obtenido = e.what();
            estado = "FAIL";
            exito = false;
        } catch (...) {
            obtenido = "Error no identificado";
            estado = "FAIL";
            exito = false;
        }
        cout << caso.id << '\t' << caso.tipo << '\t' << caso.nombre << '\t'
             << caso.datos << '\t' << caso.esperado << '\t'
             << obtenido << '\t' << estado << '\n';
    }
    return exito ? 0 : 1;
}
