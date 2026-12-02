from pathlib import Path
import csv
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
PROGRAM = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT / "apex_move"
OUTPUT = ROOT / "evidencias"
OUTPUT.mkdir(exist_ok=True)


def ejecutar(entrada):
    proceso = subprocess.run([str(PROGRAM)], input=entrada, text=True,
                             stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                             timeout=10)
    return proceso.returncode, proceso.stdout, proceso.stderr


def caso(id_, nombre, lineas, esperados, prohibidos=()):
    entrada = '\n'.join(lineas) + '\n'
    codigo, salida, errores = ejecutar(entrada)
    faltantes = [texto for texto in esperados if texto not in salida]
    indebidos = [texto for texto in prohibidos if texto in salida]
    exito = codigo == 0 and not faltantes and not indebidos
    archivo = OUTPUT / f"consola_{id_}.txt"
    archivo.write_text("ENTRADA:\n" + entrada + "\nSALIDA:\n" + salida + "\nSTDERR:\n" + errores, encoding="utf-8")
    observado = "; ".join(esperados) if exito else f"Faltantes: {faltantes}; no permitidos: {indebidos}; retorno={codigo}"
    return (id_, "Consola", nombre, " / ".join(lineas[:8]), "; ".join(esperados), observado,
            "PASS" if exito else "FAIL", archivo.name)


def principal():
    casos = [
        caso("F10", "Opcion invalida del menu", ["15","4"], ["Opcion invalida.", "Fin del programa."]),
        caso("F11", "Salir del programa", ["4"], ["Fin del programa."]),
        caso("C01", "Registro y busqueda de punta a punta", ["1","1","Residencial prueba","1RES","12","Normal","4","2","1","101","5","4"],
             ["registrada correctamente con ID 101", "Residencial prueba", "12.00", "Fin del programa."]),
        caso("C02", "Entrada de tiempo negativa corregida", ["1","1","X","1RES","-5","12","","4","4"],
             ["Tiempo invalido", "registrada correctamente con ID 101"]),
        caso("C03", "Categoria invalida y nueva entrada", ["1","1","X","4","1RES","12","","4","4"],
             ["Categoria invalida", "registrada correctamente con ID 101"]),
        caso("C04", "Etiqueta vacia corregida", ["1","1","","X","1RES","12","","4","4"],
             ["Etiqueta invalida", "registrada correctamente con ID 101"]),
        caso("C05", "Observacion de 101 caracteres corregida", ["1","1","X","1RES","12","x"*101,"","4","4"],
             ["Observacion invalida", "registrada correctamente con ID 101"]),
        caso("C06", "Tiempo decimal con coma", ["1","1","X","1RES","12,5","","4","2","1","101","5","4"],
             ["registrada correctamente con ID 101", "12.50"]),
        caso("C07", "Carga y estadisticas generales en consola", ["3","2","4","1","3","5","4"],
             ["Se cargaron 6", "Cantidad de mediciones: 6", "Media: 14.00", "Mediana: 13.00",
              "Desviacion estandar poblacional: 6.32", "Bajos: 1 (16.67%)",
              "Esperados: 4 (66.67%)", "Altos: 1 (16.67%)"]),
        caso("C08", "Estadisticas comerciales en consola", ["3","2","4","2","2COM","3","5","4"],
             ["Comercial (2COM)", "Cantidad de mediciones: 2", "Media: 22.00", "Mediana: 22.00",
              "Desviacion estandar poblacional: 2.00", "Bajos: 0 (0.00%)",
              "Esperados: 1 (50.00%)", "Altos: 1 (50.00%)"]),
        caso("C09", "Demo no borra recorrido previo", ["1","1","Original","1RES","10","","4","3","2","2","5","4"],
             ["No se cargaron datos: la lista debe estar vacia.", "Original"],
             ["Se cargaron 6 recorridos"]),
        caso("C10", "ID despues de eliminar en consola", ["1","1","X","1RES","10","","3","101","1","Y","1RES","12","","4","4"],
             ["registrada correctamente con ID 101", "eliminada correctamente", "registrada correctamente con ID 102"]),
        caso("C11", "Modificacion en consola conserva ID", ["1","1","X","1RES","10","","2","101","Y","2COM","18","","4","2","1","101","5","4"],
             ["Medicion 101 modificada correctamente", "Y", "Comercial (2COM)", "18.00"]),
        caso("C12", "Estadisticas sin datos en consola", ["2","4","1","3","5","4"],
             ["Cantidad de mediciones: 0", "No existen mediciones para calcular estadisticas."]),
        caso("C13", "Entrada no numerica en menu", ["abc","4"],
             ["Opcion invalida.", "Fin del programa."]),
        caso("C14", "Filtrado en consola", ["3","2","3","2COM","5","4"],
             ["Recorrido comercial 1", "Recorrido comercial 2"],
             ["Recorrido residencial 1", "Recorrido universitario 1"]),
        caso("C15", "Submenus con vuelta a principal", ["1","4","2","5","4"],
             ["=== Gestion ===", "=== Consulta y analisis ===", "Fin del programa."]),
        caso("C16", "ID inexistente desde consola", ["2","1","999","5","4"],
             ["No existe una medicion con el ID 999."]),
        caso("C17", "Numeros y textos invalidos de ID", ["2","1","abc","-5","999","5","4"],
             ["Identificador invalido", "No existe una medicion con el ID 999."]),
    ]
    codigo, salida, errores = ejecutar("")
    archivo = OUTPUT / "consola_C18.txt"
    archivo.write_text("ENTRADA: EOF\nSALIDA:\n"+salida+"\nSTDERR:\n"+errores,encoding="utf-8")
    casos.append(("C18","Consola","EOF finaliza sin bloqueo","EOF","Codigo 0 y finalizacion",
                  "codigo="+str(codigo)+";fin="+str("Fin del programa." in salida),
                  "PASS" if codigo==0 and "Fin del programa." in salida else "FAIL", archivo.name))
    with (OUTPUT / "pruebas_consola.tsv").open("w", encoding="utf-8", newline="") as f:
        escritor=csv.writer(f,delimiter="\t")
        escritor.writerows(casos)
    for c in casos:
        print(f"{c[0]} {c[6]} {c[2]}")
    print(f"TOTAL={len(casos)}; PASS={sum(c[6]=='PASS' for c in casos)}; FAIL={sum(c[6]=='FAIL' for c in casos)}")
    return 0 if all(c[6] == "PASS" for c in casos) else 1

if __name__ == '__main__':
    sys.exit(principal())
