#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <sstream>

using namespace std;

// Clases
#include "Amistad.h"
#include "Canal.h"
#include "CanalPrivado.h"
#include "CanalPublico.h"
#include "ContenidoMensaje.h"
#include "Emoji.h"
#include "Estado.h"
#include "Hilo.h"
#include "Mensaje.h"
#include "MensajeTexto.h"
#include "MensajeArchivo.h"
#include "notificacion.h"
#include "RegistroActividad.h"
#include "Rol.h"
#include "Usuario.h"

// Estructuras
#include "FuncionesHash.h"
#include "TablaHash.h"
#include "Utilidades.h"
#include "ListaDoble.h"
#include "Cola.h"
#include "Pila.h"

//Ordenamientos avanzados
#include "QuickSort.h"
#include "HeapSort.h"
#include "MergeSort.h"
#include "TimSort.h"

//Arboles y Grafos
#include "AVL.h"
#include "Grafo.h"

class SlackSistema {
private:
    ListaDoble<Usuario> usuarios;
    ListaDoble<Mensaje> mensajes;
    ListaDoble<Canal*> canales;
    ListaDoble<Hilo> hilos;
    ListaDoble<Rol> roles;
    ListaDoble<Estado> estados;
    ListaDoble<Amistad> amistades;
    ListaDoble<RegistroActividad> actividad;
    Pila<Mensaje> ediciones;
    Cola<Notificacion> notificaciones;

    // Indices Hash: por ID entero y por nombre de canal (cadena)
    TablaHash<int, Usuario*> indiceUsuarios;
    TablaHash<int, Canal*> indiceCanales;
    TablaHash<string, Canal*> indiceCanalesNombre;

    //
    ArbolAVL<int, Mensaje> arbolMensajesAVL;
    ArbolAVL<int, Canal*> arbolCanalesAVL;
    Grafo<int> grafoInteracciones;


    int nextUserId, nextCanalId, nextMensajeId, nextHiloId, nextNotifId, nextActId, nextAmistadId;

    void liberarCanales() {
        arbolCanalesAVL.limpiar();
        NodoDoble<Canal*>* actual = canales.getCabeza();
        while (actual != nullptr) {
            delete actual->dato;
            actual = actual->siguiente;
        }
        canales.limpiar();
        indiceCanales.limpiar();
        indiceCanalesNombre.limpiar();
    }

    void reconstruirIndicesAVL() {
        arbolMensajesAVL.limpiar();
        arbolCanalesAVL.limpiar();

        const int limiteMensajes = 5000;
        auto recientes = mensajes.filtrar(
            [](const Mensaje&) { return true; }, limiteMensajes, true);
        for (const auto& mensaje : recientes) {
            arbolMensajesAVL.insertar(mensaje.id, mensaje);
        }

        for (Canal* canal : canales.aVector()) {
            arbolCanalesAVL.insertar(canal->getId(), canal);
        }
    }

    int leerEnteroSeguro() {
        string linea;
        if (!getline(cin, linea)) return -1;

        istringstream entrada(linea);
        int valor;
        char sobrante;
        if (!(entrada >> valor) || (entrada >> sobrante)) return -1;
        return valor;
    }

    void registrarLog(int idUsuario, const string& accion, const string& detalle) {
        actividad.insertarFinal(RegistroActividad(
            nextActId++, idUsuario, obtenerTimestampActual(), accion, detalle
        ));
    }

    int imprimirRespuestasRec(const vector<Mensaje>& msgsCanal, int idPadre, int nivel) {
        int contador = 0;
        for (const auto& m : msgsCanal) {
            if (m.idPadre == idPadre) {
                for (int i = 0; i < nivel; i++) cout << "    |--- ";
                cout << "[Respuesta #" << m.id << "] Autor " << m.idAutor << ": " << m.contenido << "\n";
                contador += 1 + imprimirRespuestasRec(msgsCanal, m.id, nivel + 1);
            }
        }
        return contador;
    }

    // Generador del dataset para las 150k datos
    string generarContenidoAleatorio(int idMensaje, int nUsuarios, string& tipoOut) {
        const char* verbos[] = {
            "Revisando", "Subiendo", "Validando", "Corrigiendo", "Compilando", "Probando",
            "Optimizando", "Documentando", "Analizando", "Desplegando", "Integrando", "Verificando",
            "Actualizando", "Depurando", "Coordinando", "Compartiendo", "Exportando", "Consultando",
            "Codificando", "Produciendo", "Implementando", "Ejecutando", "Recopilando"
        };
        const char* sustantivos[] = {
            "el diagrama UML", "la lista doble", "el algoritmo QuickSort", "la pila de ediciones",
            "la cola de notificaciones", "el historial en txt", "los canales privados", "el hilo recursivo",
            "el modulo de usuarios", "la tabla hash", "el reporte de complejidad", "los permisos de acceso",
            "la interfaz en consola", "el commit final", "las pruebas unitarias", "el parser de archivos",
            "el ordenamiento MergeSort", "el monticulo HeapSort", "la estructura de datos", "el sprint actual",
            "las historias de usuario", "las Funcionales", "las Epicas de la aplicacion", "el feedback de la reunion"
        };
        const char* complementos[] = {
            "para la entrega de hoy", "sin errores de memoria", "segun lo acordado en reunion",
            "antes del cierre del bloque", "con datos de prueba", "en el entorno local",
            "con complejidad logaritmica", "para revisar en equipo", "listo para validar",
            "con todos los casos borde", "en la rama principal", "con los filtros lambda",
            "verificado en consola", "pendiente de aprobacion", "con formato correcto",
            "para la reunion", "en la aplicacion", "con las Epicas", "del sprint actual"
        };
        const char* archivos[] = {
            "diagrama_uml.png", "informe_tb2.pdf", "main.cpp", "estructuras.h",
            "capturas_consola.zip", "analisis_bigo.docx", "dataset_prueba.txt", "notas_reunion.md",
            "informe_tb1.pdf", "algoritmos_avanzado.h", "funcionalidades.cpp", "tb2.zip"
        };
        const char* emojis[] = {
            "rocket", "white_check_mark", "eyes", "thumbsup", "fire", "computer", "clap", "bulb", "kisses",
            "tree", "water", "heart", "monkey", "joy", "happy", "sad", "crying"
        };

        int modo = rand() % 10;
        if (modo == 0) {
            tipoOut = "archivo";
            return string("[") + archivos[rand() % 8] + "]";
        }
        else if (modo == 1) {
            tipoOut = "emoji";
            return string(":") + emojis[rand() % 8] + ":";
        }
        else {
            tipoOut = "texto";
            string frase = string(verbos[rand() % 18]) + " " +
                sustantivos[rand() % 20] + " " +
                complementos[rand() % 15];
            if (rand() % 4 == 0) {
                int idMencion = aleatorioRango(nUsuarios) + 1;
                frase += " @" + to_string(idMencion);
            }
            if (rand() % 3 == 0) {
                frase += " (ref #" + to_string(idMensaje) + ")";
            }
            return frase;
        }
    }

    // Divide una cadena usando un delimitador
    vector<string> separarCadena(const string& linea, char delim) {
        vector<string> partes;
        string actual = "";
        for (int i = 0; i < (int)linea.length(); i++) {
            if (linea[i] == delim) {
                partes.push_back(actual);
                actual = "";
            }
            else if (linea[i] != '\r') {
                actual += linea[i];
            }
        }
        partes.push_back(actual);
        return partes;
    }

public:
    SlackSistema() : indiceUsuarios(15013), indiceCanales(1009), indiceCanalesNombre(1009) {
        nextUserId = 1;
        nextCanalId = 1;
        nextMensajeId = 1;
        nextHiloId = 1;
        nextNotifId = 1;
        nextActId = 1;
        nextAmistadId = 1;

        srand((unsigned int)time(nullptr));

        roles.insertarFinal(Rol(1, "Admin", "Administrador total del workspace"));
        roles.insertarFinal(Rol(2, "Miembro", "Miembro estandar de canales"));

        // Carga inicial con el dataset base de 150,000 registros
        generarDataset150k();
    }

    ~SlackSistema() {
        liberarCanales();
    }

    // ------------------------------------------------------------------------
    // GENERADOR Y CARGADOR DE 150,000 REGISTROS COMO BASE DEL SISTEMA
    // (Usuarios + Canales + Mensajes + Notificaciones + Historial de Ediciones)
    // ------------------------------------------------------------------------
    void generarDataset150k() {
        cout << "Generando 150 000 dataset\n";

        liberarCanales();
        usuarios.limpiar();
        mensajes.limpiar();
        hilos.limpiar();
        estados.limpiar();
        amistades.limpiar();
        actividad.limpiar();
        ediciones.limpiar();
        notificaciones.limpiar();
        indiceUsuarios.limpiar();

        nextUserId = 1;
        nextCanalId = 1;
        nextMensajeId = 1;
        nextHiloId = 1;
        nextNotifId = 1;
        nextActId = 1;
        nextAmistadId = 1;

        // Distribucion exacta = 150,000 registros:
        // 1) Usuarios:                10,000
        // 2) Canales:                    500
        // 3) Mensajes:               100,000
        // 4) Notificaciones:          24,500
        // 5) Historial de ediciones:  15,000
        // Total = 150,000
        const int N_USR = 10000;
        const int N_CHN = 500;
        const int N_MSG = 100000;
        const int N_NOT = 24500;
        const int N_EDI = 15000;

        const char* nombres[] = {
            "Jaime", "Walter", "Efer", "John", "Rodrigo", "Abraham", "Camila", "Valeria",
            "Mateo", "Lucas", "Sofia", "Diego", "Andrea", "Sebastian", "Lucia", "Gabriel",
            "Mariana", "Carlos", "Fernanda", "Joaquin", "Renata", "Alejandro", "Paula", "Nicolas"
        };
        const char* apellidos[] = {
            "Rojas", "Cochachi", "Avila", "Arias", "Mallqui", "Sopla", "Torres", "Mendoza",
            "Quispe", "Vargas", "Castillo", "Ramos", "Flores", "Chavez", "Salazar", "Paredes",
            "Huaman", "Delgado", "Morales", "Rios", "Vega", "Campos", "Herrera", "Ortiz"
        };
        const char* temasCanal[] = {
            "general", "proyecto-tb2", "algoritmos", "backend", "frontend", "devops",
            "avisos", "consultas", "arquitectura", "testing", "base-datos", "diseno-uml",
            "sprints", "documentacion", "recursos", "equipo-core"
        };
        const char* tiposNotif[] = {
            "mencion", "mensaje_nuevo", "respuesta_hilo", "cambio_estado"
        };

        // Conteo real de mensajes por canal para coherencia exacta
        vector<int> conteoPorCanal(N_CHN + 1, 0);

        ofstream out("dataset_150k.txt");

        // 1. Generar 10,000 Usuarios
        for (int i = 1; i <= N_USR; i++) {
            string nom = string(nombres[rand() % 24]) + " " +
                apellidos[rand() % 24] + " " +
                apellidos[rand() % 24];
            string mail = "u2026" + to_string(10000 + i) + "@upc.edu.pe";
            string est = (rand() % 4 == 0) ? "ausente" : "activo";
            string rol = (i <= 50 || rand() % 25 == 0) ? "Admin" : "Miembro";

            Usuario u(i, nom, mail, est, rol);
            Usuario* ptrU = usuarios.insertarFinal(u);
            indiceUsuarios.insertar(i, ptrU);
            out << "U|" << i << "|" << nom << "|" << mail << "|" << est << "|" << rol << "\n";
        }
        nextUserId = N_USR + 1;

        // Pre-asignar canal para cada mensaje para que cantidadMensajes sea 100% coherente
        vector<int> canalDeMensaje(N_MSG + 1);
        for (int i = 1; i <= N_MSG; i++) {
            int cId = aleatorioRango(N_CHN) + 1;
            canalDeMensaje[i] = cId;
            conteoPorCanal[cId]++;
        }

        // 2. Generar 500 Canales (Publicos y Privados)
        for (int i = 1; i <= N_CHN; i++) {
            string nom = string("#") + temasCanal[rand() % 16] + "-" + to_string(i);
            bool esPrivado = (rand() % 4 == 0);
            Canal* c = nullptr;
            if (esPrivado) {
                vector<int> permitidos = { 1, 2, 3, aleatorioRango(N_USR) + 1 };
                c = new CanalPrivado(i, nom, conteoPorCanal[i], permitidos);
            }
            else {
                c = new CanalPublico(i, nom, conteoPorCanal[i]);
            }
            canales.insertarFinal(c);
            indiceCanales.insertar(i, c);
            indiceCanalesNombre.insertar(nom, c);
            out << "C|" << i << "|" << nom << "|" << c->getTipo() << "|" << conteoPorCanal[i] << "\n";
        }
        nextCanalId = N_CHN + 1;

        // 3. Generar 100,000 Mensajes con contenido variado e hilos coherentes por canal
        vector<int> ultimoMensajePorCanal(N_CHN + 1, 0);
        for (int i = 1; i <= N_MSG; i++) {
            int autor = aleatorioRango(N_USR) + 1;
            int canal = canalDeMensaje[i];
            int padre = 0;
            if (ultimoMensajePorCanal[canal] > 0 && rand() % 6 == 0) {
                padre = ultimoMensajePorCanal[canal];
            }
            ultimoMensajePorCanal[canal] = i;

            int mes = (rand() % 3) + 9; // Septiembre - Noviembre
            int dia = (rand() % 28) + 1;
            int hora = rand() % 24;
            int min = rand() % 60;
            string fecha = "2026-" + dosDigitos(mes) + "-" + dosDigitos(dia) + " " +
                dosDigitos(hora) + ":" + dosDigitos(min);

            string tipoCont;
            string contenido = generarContenidoAleatorio(i, N_USR, tipoCont);

            Mensaje m(i, autor, canal, padre, tipoCont, contenido, fecha);
            mensajes.insertarFinal(m);
            if (padre > 0) {
                hilos.insertarFinal(Hilo(nextHiloId++, padre));
            }
            out << "M|" << i << "|" << autor << "|" << canal << "|" << padre << "|" << tipoCont << "|" << contenido << "|" << fecha << "\n";
        }
        nextMensajeId = N_MSG + 1;

        // 4. Generar 24,500 Notificaciones en la Cola
        for (int i = 1; i <= N_NOT; i++) {
            int idU = aleatorioRango(N_USR) + 1;
            int idM = aleatorioRango(N_MSG) + 1;
            string tNotif = tiposNotif[rand() % 4];
            Notificacion n(i, idU, idM, tNotif, false);
            notificaciones.encolar(n);
            out << "N|" << i << "|" << idU << "|" << idM << "|" << tNotif << "|0\n";
        }
        nextNotifId = N_NOT + 1;

        // 5. Generar 15,000 Historiales de Ediciones en la Pila
        for (int i = 1; i <= N_EDI; i++) {
            int idMRef = aleatorioRango(N_MSG) + 1;
            int autor = aleatorioRango(N_USR) + 1;
            int canal = canalDeMensaje[idMRef];
            string tipoTmp;
            string textoPrevio = "[Borrador v" + to_string((rand() % 3) + 1) + "] " +
                generarContenidoAleatorio(idMRef, N_USR, tipoTmp);
            string fecha = "2026-11-" + dosDigitos((rand() % 20) + 1) + " " +
                dosDigitos(rand() % 24) + ":" + dosDigitos(rand() % 60);

            Mensaje versionPrevia(idMRef, autor, canal, 0, "texto", textoPrevio, fecha);
            ediciones.push(versionPrevia);
            out << "E|" << idMRef << "|" << autor << "|" << canal << "|" << textoPrevio << "|" << fecha << "\n";
        }

        //6. Poblar los 2 Arboles Balanceados (AVL) y el Grafo de Interacciones
        reconstruirIndicesAVL();
        grafoInteracciones.limpiar();


        // Construir grafo de interacciones entre usuarios (menciones)
        for (int i = 1; i <= 1500; i++) {
            int uOrigen = aleatorioRango(N_USR) + 1;
            int uDestino = aleatorioRango(N_USR) + 1;
            if (uOrigen != uDestino) {
                grafoInteracciones.agregarArista(uOrigen, uDestino, 1, "mencion", false);
            }
        }

        out.close();

        long totalDataset = (long)usuarios.getTamano() +
            (long)canales.getTamano() +
            (long)mensajes.getTamano() +
            (long)notificaciones.getTamano() +
            (long)ediciones.getTamano();

        registrarLog(1, "GENERACION_DATASET", "Dataset base creado con " + to_string(totalDataset) + " registros");

        cout << "Total dataset creado: " << totalDataset << " registros\n";
        cout << "  - Usuarios:               " << usuarios.getTamano() << "\n";
        cout << "  - Canales:                " << canales.getTamano() << "\n";
        cout << "  - Mensajes:               " << mensajes.getTamano() << "\n";
        cout << "  - Notificaciones:         " << notificaciones.getTamano() << "\n";
        cout << "  - Historial de ediciones: " << ediciones.getTamano() << "\n";
    }
    // ------------------------------------------------------------------------
    // OPCIÓN 1: MENÚ CANALES
    // ------------------------------------------------------------------------
    void menuCanales() {
        int op = 0;
        do {
            cout << "\nCANALES\n";
            auto listaC = canales.filtrar([](Canal*) { return true; }, -1, false);
            for (const auto& c : listaC) {
                cout << "[" << c->getId() << "] " << c->getNombre() << " | " << c->getTipo()
                    << " | " << c->getCantidadMensajes() << " mensajes\n";
            }
            cout << "1. Abrir canal\n";
            cout << "2. Crear canal\n";
            cout << "3. Agregar usuario a canal privado\n";
            cout << "4. Cambiar tipo publico/privado\n";
            cout << "5. Buscar canal por nombre (Hash String O(1))\n";
            cout << "0. Volver\n";
            cout << "Elige una opcion: ";
            op = leerEnteroSeguro();
            if (!cin) return;
            if (op == -1) continue;

            if (op == 1) {
                int idC, idU;
                cout << "ID del canal que deseas abrir: ";
                idC = leerEnteroSeguro();
                cout << "ID del usuario que ingresa: ";
                idU = leerEnteroSeguro();

                Canal** ptrC = indiceCanales.buscar(idC);
                if (ptrC == nullptr) {
                    cout << "Error: Canal no encontrado.\n";
                    continue;
                }
                Canal* canal = *ptrC;

                if (!canal->puedeEntrar(idU)) {
                    cout << "ACCESO DENEGADO: El canal " << canal->getNombre() << " es privado y el usuario #" << idU << " no tiene permiso.\n";
                    registrarLog(idU, "ACCESO_DENEGADO", "Intento abrir canal privado #" + to_string(idC));
                    continue;
                }

                cout << "\n" << canal->getNombre() << " (" << canal->getTipo() << ")\n";
                auto msgsCanal = mensajes.filtrar([idC](const Mensaje& m) {
                    return m.idCanal == idC;
                    }, -1, false);

                if (!msgsCanal.empty()) {
                    mergeSort(msgsCanal, 0, (int)msgsCanal.size() - 1, [](const Mensaje& a, const Mensaje& b) {
                        if (a.fecha != b.fecha) return a.fecha < b.fecha;
                        return a.id < b.id;
                        });
                }

                for (const auto& m : msgsCanal) {
                    Usuario** u = indiceUsuarios.buscar(m.idAutor);
                    string nomAutor = (u != nullptr) ? (*u)->nombre : ("Usuario #" + to_string(m.idAutor));
                    cout << nomAutor << " | " << m.fecha;
                    if (m.idPadre > 0) cout << " | Respuesta a #" << m.idPadre;
                    cout << "\n  " << m.contenido << "\n";
                }
                registrarLog(idU, "ABRIR_CANAL", "Abrio " + canal->getNombre());
                cout << "Presiona Enter para volver a Canales...";
                cin.get();
            }
            else if (op == 2) {
                string nom;
                int tipoOp;
                cout << "Nombre del canal (ej. #devops): ";
                getline(cin, nom);
                if (!nom.empty() && nom[0] != '#') nom = "#" + nom;

                if (indiceCanalesNombre.buscar(nom) != nullptr) {
                    cout << "Error: Ya existe un canal con el nombre " << nom << ".\n";
                    continue;
                }

                cout << "Tipo (1 = Publico, 2 = Privado): ";
                tipoOp = leerEnteroSeguro();

                int idNuevo = nextCanalId++;
                Canal* nuevo = nullptr;
                if (tipoOp == 2) {
                    int idCreador;
                    cout << "ID del usuario inicial autorizado: ";
                    idCreador = leerEnteroSeguro();
                    nuevo = new CanalPrivado(idNuevo, nom, 0, vector<int>{idCreador});
                }
                else {
                    nuevo = new CanalPublico(idNuevo, nom, 0);
                }
                canales.insertarFinal(nuevo);
                indiceCanales.insertar(idNuevo, nuevo);
                indiceCanalesNombre.insertar(nom, nuevo);
                arbolCanalesAVL.insertar(idNuevo, nuevo);
                registrarLog(1, "CREAR_CANAL", "Creo canal " + nom + " (" + nuevo->getTipo() + ")");
                cout << "OK: Canal " << nom << " creado con ID #" << idNuevo << ".\n";
            }
            else if (op == 3) {
                int idC, idU;
                cout << "ID del canal privado: ";
                idC = leerEnteroSeguro();
                cout << "ID del usuario a autorizar: ";
                idU = leerEnteroSeguro();

                Canal** ptrC = indiceCanales.buscar(idC);
                if (ptrC != nullptr && (*ptrC)->getTipo() == "privado") {
                    if ((*ptrC)->agregarUsuario(idU)) {
                        registrarLog(idU, "AGREGAR_ACCESO", "Usuario #" + to_string(idU) + " agregado a canal #" + to_string(idC));
                        cout << "OK: Usuario #" << idU << " autorizado en " << (*ptrC)->getNombre() << ".\n";
                    }
                    else {
                        cout << "El usuario ya tenia acceso.\n";
                    }
                }
                else {
                    cout << "El canal no existe o no es privado.\n";
                }
            }
            else if (op == 4) {
                int idC;
                cout << "ID del canal a cambiar tipo: ";
                idC = leerEnteroSeguro();

                Canal** ptrC = indiceCanales.buscar(idC);
                if (ptrC != nullptr) {
                    Canal* actual = *ptrC;
                    Canal* reemplazo = nullptr;
                    if (actual->getTipo() == "publico") {
                        reemplazo = new CanalPrivado(actual->getId(), actual->getNombre(), actual->getCantidadMensajes(), vector<int>{1});
                    }
                    else {
                        reemplazo = new CanalPublico(actual->getId(), actual->getNombre(), actual->getCantidadMensajes());
                    }
                    *ptrC = reemplazo;
                    indiceCanalesNombre.insertar(reemplazo->getNombre(), reemplazo);
                    arbolCanalesAVL.insertar(reemplazo->getId(), reemplazo);
                    Canal** nodoEnLista = canales.buscarPtr([idC](Canal* c) { return c->getId() == idC; }, false);
                    if (nodoEnLista != nullptr) *nodoEnLista = reemplazo;
                    delete actual;
                    registrarLog(1, "CAMBIAR_TIPO_CANAL", "Canal #" + to_string(idC) + " cambiado a " + reemplazo->getTipo());
                    cout << "OK: Tipo de canal actualizado a '" << reemplazo->getTipo() << "'.\n";
                }
                else {
                    cout << "Canal no encontrado.\n";
                }
            }
            else if (op == 5) {
                string nomBuscar;
                cout << "Nombre exacto del canal (ej. #general-1): ";
                getline(cin, nomBuscar);
                if (!nomBuscar.empty() && nomBuscar[0] != '#') nomBuscar = "#" + nomBuscar;

                Canal** ptrC = indiceCanalesNombre.buscar(nomBuscar);
                if (ptrC != nullptr) {
                    Canal* c = *ptrC;
                    cout << "Encontrado -> [" << c->getId() << "] " << c->getNombre()
                        << " | " << c->getTipo() << " | " << c->getCantidadMensajes() << " mensajes\n";
                }
                else {
                    cout << "No se encontro ningun canal con el nombre " << nomBuscar << ".\n";
                }
            }
        } while (op != 0);
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 2: MENÚ USUARIOS
    // ------------------------------------------------------------------------
    void menuUsuarios() {
        int op = 0;
        do {
            cout << "\n================ USUARIOS ================\n";
            cout << "1. Listar usuarios\n";
            cout << "2. Registrar nuevo usuario\n";
            cout << "3. Alternar rol (Admin / Miembro)\n";
            cout << "4. Alternar estado (activo / ausente)\n";
            cout << "5. Crear amistad entre dos usuarios (A - B)\n";
            cout << "0. Volver\n";
            cout << "Opcion: ";
            op = leerEnteroSeguro();
            if (!cin) return;
            if (op == -1) continue;

            if (op == 1) {
                auto listaU = usuarios.filtrar([](const Usuario&) { return true; }, -1, false);
                for (const auto& u : listaU) {
                    cout << "[" << u.id << "] " << u.nombre << " <" << u.email << "> (" << u.estado << ", " << u.rol << ")\n";
                }
            }
            else if (op == 2) {
                string nom, mail, est, rol;
                cout << "Nombre completo: "; getline(cin, nom);
                cout << "Correo: "; getline(cin, mail);
                cout << "Estado inicial (activo/ausente): "; getline(cin, est);
                cout << "Rol inicial (Admin/Miembro): "; getline(cin, rol);

                int id = nextUserId++;
                Usuario nuevo(id, nom, mail, est, rol);
                Usuario* ptrU = usuarios.insertarFinal(nuevo);
                indiceUsuarios.insertar(id, ptrU);
                estados.insertarFinal(Estado(id, id, est, est == "activo" ? ":online:" : ":away:"));
                registrarLog(id, "REGISTRO_USUARIO", "Se registro " + nom);
                cout << "OK: Usuario registrado con ID #" << id << ".\n";
            }
            else if (op == 3) {
                int idU;
                cout << "ID del usuario: ";
                idU = leerEnteroSeguro();
                Usuario** ptrU = indiceUsuarios.buscar(idU);
                if (ptrU != nullptr) {
                    Usuario* u = *ptrU;
                    u->rol = (u->rol == "Admin") ? "Miembro" : "Admin";
                    registrarLog(idU, "CAMBIO_ROL", "Nuevo rol: " + u->rol);
                    cout << "OK: Rol de " << u->nombre << " cambiado a " << u->rol << ".\n";
                }
                else {
                    cout << "Usuario no encontrado.\n";
                }
            }
            else if (op == 4) {
                int idU;
                cout << "ID del usuario: ";
                idU = leerEnteroSeguro();
                Usuario** ptrU = indiceUsuarios.buscar(idU);
                if (ptrU != nullptr) {
                    Usuario* u = *ptrU;
                    u->estado = (u->estado == "activo") ? "ausente" : "activo";
                    estados.insertarFinal(Estado(estados.getTamano() + 1, idU, u->estado, u->estado == "activo" ? ":online:" : ":away:"));
                    registrarLog(idU, "CAMBIO_ESTADO", "Nuevo estado: " + u->estado);
                    cout << "OK: Estado de " << u->nombre << " cambiado a " << u->estado << ".\n";
                }
                else {
                    cout << "Usuario no encontrado.\n";
                }
            }
            else if (op == 5) {
                int u1, u2;
                cout << "ID Usuario 1: "; u1 = leerEnteroSeguro();
                cout << "ID Usuario 2: "; u2 = leerEnteroSeguro();
                if (u1 == u2 || indiceUsuarios.buscar(u1) == nullptr || indiceUsuarios.buscar(u2) == nullptr) {
                    cout << "IDs invalidos o iguales.\n";
                }
                else {
                    auto existe = amistades.buscarPtr([u1, u2](const Amistad& a) {
                        return (a.idUsuario1 == u1 && a.idUsuario2 == u2) || (a.idUsuario1 == u2 && a.idUsuario2 == u1);
                        }, false);
                    if (existe != nullptr) {
                        cout << "La amistad entre #" << u1 << " y #" << u2 << " ya existe.\n";
                    }
                    else {
                        amistades.insertarFinal(Amistad(nextAmistadId++, u1, u2));
                        grafoInteracciones.agregarArista(u1, u2, 1, "amistad", true);
                        registrarLog(u1, "NUEVA_AMISTAD", "Amistad entre #" + to_string(u1) + " y #" + to_string(u2));
                        cout << "OK: Amistad creada entre Usuario #" << u1 << " y Usuario #" << u2 << ".\n";
                    }
                }
            }
        } while (op != 0);
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 3: MENÚ MENSAJES E HILOS
    // ------------------------------------------------------------------------
    void menuMensajes() {
        int op = 0;
        do {
            cout << "\n================ MENSAJES ================\n";
            cout << "1. Listar mensajes\n";
            cout << "2. Publicar mensaje (Texto, Archivo o Emoji)\n";
            cout << "3. Editar mensaje existente (Guarda en Pila)\n";
            cout << "4. Ver hilo (Recursivo)\n";
            cout << "0. Volver\n";
            cout << "Opcion: ";
            op = leerEnteroSeguro();
            if (op == -1) continue;
            cin.ignore();

            if (op == 1) {
                auto ultimos = mensajes.filtrar([](const Mensaje&) { return true; }, -1, true);
                for (int i = (int)ultimos.size() - 1; i >= 0; i--) {
                    const auto& m = ultimos[i];
                    cout << "Msg#" << m.id << " [Canal:" << m.idCanal << ", Autor:" << m.idAutor << "] "
                        << m.fecha << ": " << m.contenido;
                    if (m.idPadre > 0) cout << " (Resp a #" << m.idPadre << ")";
                    cout << "\n";
                }
            }
            else if (op == 2) {
                int idCanal, idAutor, idPadre, tipoOp;
                cout << "ID del canal: "; idCanal = leerEnteroSeguro();
                cout << "ID del autor: "; idAutor = leerEnteroSeguro();
                cin.ignore();

                Canal** ptrC = indiceCanales.buscar(idCanal);
                if (ptrC == nullptr) {
                    cout << "Canal no encontrado.\n";
                    continue;
                }
                if (indiceUsuarios.buscar(idAutor) == nullptr) {
                    cout << "Usuario autor no encontrado.\n";
                    continue;
                }
                if (!(*ptrC)->puedeEntrar(idAutor)) {
                    cout << "ACCESO DENEGADO: No tienes permiso para publicar en este canal privado.\n";
                    continue;
                }

                cout << "ID mensaje padre (0 si es mensaje nuevo, >0 si es respuesta en hilo): ";
                idPadre = leerEnteroSeguro();
                cout << "Tipo de contenido (1=Texto, 2=Archivo, 3=Emoji): ";
                tipoOp = leerEnteroSeguro();
                cin.ignore();

                ContenidoMensaje* contObj = nullptr;
                if (tipoOp == 2) {
                    string nomArch;
                    cout << "Nombre del archivo (ej. informe.pdf): ";
                    getline(cin, nomArch);
                    contObj = new MensajeArchivo(nomArch);
                }
                else if (tipoOp == 3) {
                    string nomEmoji;
                    cout << "Nombre del emoji (ej. rocket): ";
                    getline(cin, nomEmoji);
                    contObj = new Emoji(nomEmoji);
                }
                else {
                    string txt;
                    cout << "Texto del mensaje: ";
                    getline(cin, txt);
                    contObj = new MensajeTexto(txt);
                }

                int idNuevo = nextMensajeId++;
                string contenidoFinal = contObj->generarContenido();
                string tipoFinal = contObj->getTipo();
                delete contObj;

                Mensaje nuevo(idNuevo, idAutor, idCanal, idPadre, tipoFinal, contenidoFinal, obtenerTimestampActual());
                mensajes.insertarFinal(nuevo);
                arbolMensajesAVL.insertar(idNuevo, nuevo);
                (*ptrC)->incrementarMensajes();

                if (idPadre > 0) {
                    hilos.insertarFinal(Hilo(nextHiloId++, idPadre));
                    Mensaje* msgPadre = mensajes.buscarPtr([idPadre](const Mensaje& m) { return m.id == idPadre; }, true);
                    if (msgPadre != nullptr && msgPadre->idAutor != idAutor) {
                        notificaciones.encolar(Notificacion(nextNotifId++, msgPadre->idAutor, idNuevo, "respuesta_hilo", false));
                    }
                }

                // Detectar mencion @ID en el texto
                int posArroba = -1;
                for (int i = 0; i < (int)contenidoFinal.length(); i++) {
                    if (contenidoFinal[i] == '@') {
                        posArroba = i;
                        break;
                    }
                }
                if (posArroba != -1 && posArroba + 1 < (int)contenidoFinal.length() &&
                    contenidoFinal[posArroba + 1] >= '0' && contenidoFinal[posArroba + 1] <= '9') {
                    int idMencionado = 0;
                    int k = posArroba + 1;
                    while (k < (int)contenidoFinal.length() &&
                        contenidoFinal[k] >= '0' && contenidoFinal[k] <= '9') {
                        idMencionado = idMencionado * 10 + (contenidoFinal[k] - '0');
                        k++;
                    }
                    notificaciones.encolar(Notificacion(nextNotifId++, idMencionado, idNuevo, "mencion", false));
                    grafoInteracciones.agregarArista(idAutor, idMencionado, 1, "mencion", false);
                }
                else {
                    notificaciones.encolar(Notificacion(nextNotifId++, idAutor, idNuevo, "mensaje_nuevo", false));
                }

                registrarLog(idAutor, "PUBLICAR_MENSAJE", "Publico Msg#" + to_string(idNuevo) + " en Canal#" + to_string(idCanal));
                cout << "OK: Mensaje publicado con ID #" << idNuevo << " -> " << contenidoFinal << "\n";
            }
            else if (op == 3) {
                int idM;
                cout << "ID del mensaje a editar: ";
                idM = leerEnteroSeguro();
                cin.ignore();

                Mensaje* m = mensajes.buscarPtr([idM](const Mensaje& x) { return x.id == idM; }, true);
                if (m == nullptr) {
                    cout << "Mensaje no encontrado.\n";
                }
                else {
                    cout << "Contenido actual: " << m->contenido << "\n";
                    cout << "Nuevo contenido: ";
                    string nuevoTxt;
                    getline(cin, nuevoTxt);

                    ediciones.push(*m);
                    m->contenido = nuevoTxt;
                    m->fecha = obtenerTimestampActual();
                    arbolMensajesAVL.insertar(m->id, *m);
                    registrarLog(m->idAutor, "EDITAR_MENSAJE", "Edito Msg#" + to_string(idM));
                    cout << "OK: Mensaje actualizado. Version anterior guardada en la pila de ediciones.\n";
                }
            }
            else if (op == 4) {
                int idRaiz;
                cout << "ID del mensaje raiz: ";
                idRaiz = leerEnteroSeguro();
                cin.ignore();

                Mensaje* raiz = mensajes.buscarPtr([idRaiz](const Mensaje& m) { return m.id == idRaiz; }, true);
                if (raiz == nullptr) {
                    cout << "Mensaje raiz no encontrado.\n";
                }
                else {
                    cout << "\n=== HILO DE CONVERSACION RECURSIVO ===\n";
                    cout << "[Raiz #" << raiz->id << "] " << raiz->contenido << "\n";
                    auto msgsCanal = mensajes.filtrar([raiz](const Mensaje& m) {
                        return m.idCanal == raiz->idCanal && m.idPadre > 0;
                        }, -1, false);
                    int totalResp = imprimirRespuestasRec(msgsCanal, idRaiz, 1);
                    cout << "Total respuestas acumuladas: " << totalResp << "\n";
                }
            }
        } while (op != 0);
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 4: HISTORIAL DE EDICIONES (PILA LIFO)
    // ------------------------------------------------------------------------
    void menuEdiciones() {
        int op = 0;
        do {
            cout << "\n================ HISTORIAL DE EDICIONES (PILA) ================\n";
            cout << "Ediciones respaldadas en pila: " << ediciones.getTamano() << "\n";
            cout << "1. Ver pila de ediciones\n";
            cout << "2. Deshacer ultima edicion (Pop y restaurar)\n";
            cout << "3. Ver edicion mas antigua (verFondo)\n";
            cout << "4. Deshacer varias ediciones en lote (deshacerLote)\n";
            cout << "0. Volver\n";
            cout << "Opcion: ";
            op = leerEnteroSeguro();
            if (op == -1) continue;
            cin.ignore();

            if (op == 1) {
                if (ediciones.estaVacia()) {
                    cout << "No hay ediciones en la pila.\n";
                }
                else {
                    for (const auto& m : ediciones.listarTodos(-1)) {
                        cout << "Msg#" << m.id << " [Autor:" << m.idAutor << "] (" << m.fecha << ") -> Version previa: " << m.contenido << "\n";
                    }
                }
            }
            else if (op == 2) {
                if (ediciones.estaVacia()) {
                    cout << "La pila esta vacia.\n";
                }
                else {
                    Mensaje previa = ediciones.top();
                    ediciones.pop();
                    Mensaje* actual = mensajes.buscarPtr([&previa](const Mensaje& m) { return m.id == previa.id; }, true);
                    if (actual != nullptr) {
                        actual->contenido = previa.contenido;
                        actual->fecha = previa.fecha;
                    }
                    registrarLog(previa.idAutor, "DESHACER_EDICION", "Restauro Msg#" + to_string(previa.id));
                    cout << "OK: Msg#" << previa.id << " restaurado a: \"" << previa.contenido << "\"\n";
                }
            }
            else if (op == 3) {
                if (ediciones.estaVacia()) cout << "La pila esta vacia.\n";
                else {
                    Mensaje fondo = ediciones.verFondo();
                    cout << "Edicion mas antigua en el fondo: Msg#" << fondo.id << " -> \"" << fondo.contenido << "\"\n";
                }
            }
            else if (op == 4) {
                if (ediciones.estaVacia()) {
                    cout << "La pila esta vacia.\n";
                }
                else {
                    int k;
                    cout << "Cantidad de ediciones a deshacer en lote: ";
                    k = leerEnteroSeguro();
                    cin.ignore();
                    auto lote = ediciones.deshacerLote(k);
                    for (const auto& previa : lote) {
                        Mensaje* actual = mensajes.buscarPtr([&previa](const Mensaje& m) { return m.id == previa.id; }, true);
                        if (actual != nullptr) {
                            actual->contenido = previa.contenido;
                            actual->fecha = previa.fecha;
                        }
                    }
                    registrarLog(1, "DESHACER_LOTE", "Restauro " + to_string(lote.size()) + " ediciones en lote");
                    cout << "OK: Se restauraron " << lote.size() << " ediciones de la pila.\n";
                }
            }
        } while (op != 0);
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 5: NOTIFICACIONES
    // ------------------------------------------------------------------------
    void menuNotificaciones() {
        int op = 0;
        do {
            cout << "\n================ NOTIFICACIONES ================\n";
            cout << "1. Ver notificaciones\n";
            cout << "2. Marcar como leida la siguiente\n";
            cout << "3. Procesar varias\n";
            cout << "4. Filtrar notificaciones por tipo (filtrarSi)\n";
            cout << "0. Volver\n";
            cout << "Opcion: ";
            op = leerEnteroSeguro();
            if (op == -1) continue;
            cin.ignore();

            if (op == 1) {
                if (notificaciones.estaVacia()) {
                    cout << "No hay notificaciones pendientes.\n";
                }
                else {
                    for (const auto& n : notificaciones.listarTodos(-1)) {
                        cout << "  Notificacion#" << n.id << " [Usuario:" << n.idUsuario << "] "
                            << n.tipo << " [" << (n.leida ? "LEIDA" : "PENDIENTE") << "]\n";
                    }
                }
            }
            else if (op == 2) {
                if (notificaciones.estaVacia()) {
                    cout << "No hay notificaciones pendientes.\n";
                }
                else {
                    Notificacion n = notificaciones.obtenerFrente();
                    notificaciones.desencolar();
                    cout << "OK: Notificacion#" << n.id << " [Usuario:" << n.idUsuario << "] (" << n.tipo << ") marcada como LEIDA.\n";
                }
            }
            else if (op == 3) {
                int k;
                cout << "Cantidad de notificaciones a procesar en lote: ";
                k = leerEnteroSeguro();
                cin.ignore();
                int proc = notificaciones.desencolarLote(k);
                cout << "OK: Se procesaron " << proc << " notificaciones de la cola.\n";
            }
            else if (op == 4) {
                string tipoBuscado;
                cout << "Tipo a filtrar (mencion / mensaje_nuevo / respuesta_hilo / cambio_estado): ";
                getline(cin, tipoBuscado);
                auto filtradas = notificaciones.filtrarSi([&tipoBuscado](const Notificacion& n) {
                    return n.tipo == tipoBuscado;
                    });
                cout << "Encontradas " << filtradas.size() << " notificaciones de tipo '" << tipoBuscado << "':\n";
                for (const auto& n : filtradas) {
                    cout << "  Notificacion#" << n.id << " [Usuario:" << n.idUsuario << "] Msg#" << n.idMensaje << "\n";
                }
            }
        } while (op != 0);
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 6: ORDENAR CANALES (QUICKSORT Y TIMSORT)
    // ------------------------------------------------------------------------
    void menuOrdenarCanales() {
        cout << "\n================ ORDENAR CANALES ================\n";
        cout << "1. Por actividad / cantidad de mensajes (QuickSort)\n";
        cout << "2. Alfabeticamente por nombre (TimSort)\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        int op = leerEnteroSeguro();
        if (op <= 0) return;
        cin.ignore();

        vector<Canal*> vec = canales.aVector();
        if (op == 1) {
            if (!vec.empty()) {
                quickSort(vec, 0, (int)vec.size() - 1, [](Canal* a, Canal* b) {
                    return a->getCantidadMensajes() > b->getCantidadMensajes();
                    });
            }
            cout << "\n>> Canales ordenados por actividad (QuickSort):\n";
        }
        else if (op == 2) {
            if (!vec.empty()) {
                timSort(vec, [](Canal* a, Canal* b) {
                    return a->getNombre() < b->getNombre();
                    });
            }
            cout << "\n>> Canales ordenados alfabeticamente (TimSort):\n";
        }
        else {
            cout << "Opcion invalida.\n";
            return;
        }

        for (int i = 0; i < (int)vec.size(); i++) {
            cout << "Canal#" << vec[i]->getId() << " " << vec[i]->getNombre()
                << " (" << vec[i]->getTipo() << ") - Msgs: " << vec[i]->getCantidadMensajes() << "\n";
        }
    }
    // ------------------------------------------------------------------------
    // OPCIÓN 7: ORDENAR USUARIOS (MERGESORT Y QUICKSORT)
    // ------------------------------------------------------------------------
    void menuOrdenarUsuarios() {
        cout << "\n================ ORDENAR USUARIOS ================\n";
        cout << "1. Alfabeticamente por nombre (MergeSort)\n";
        cout << "2. Por rol y nombre (QuickSort)\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        int op = leerEnteroSeguro();
        if (op <= 0) return;
        cin.ignore();

        vector<Usuario> vec = usuarios.aVector();
        if (op == 1) {
            if (!vec.empty()) {
                mergeSort(vec, 0, (int)vec.size() - 1, [](const Usuario& a, const Usuario& b) {
                    return a.nombre <= b.nombre;
                    });
            }
            cout << "\n>> Usuarios ordenados alfabeticamente (MergeSort):\n";
        }
        else if (op == 2) {
            if (!vec.empty()) {
                quickSort(vec, 0, (int)vec.size() - 1, [](const Usuario& a, const Usuario& b) {
                    if (a.rol != b.rol) return a.rol < b.rol;
                    return a.nombre < b.nombre;
                    });
            }
            cout << "\n>> Usuarios ordenados por rol y nombre (QuickSort):\n";
        }
        else {
            cout << "Opcion invalida.\n";
            return;
        }

        for (int i = 0; i < (int)vec.size(); i++) {
            cout << "[" << vec[i].id << "] " << vec[i].nombre << " <" << vec[i].email
                << "> (" << vec[i].estado << ", " << vec[i].rol << ")\n";
        }
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 8: ORDENAR MENSAJES (HEAPSORT Y TIMSORT)
    // ------------------------------------------------------------------------
    void menuOrdenarMensajes() {
        cout << "\n================ ORDENAR MENSAJES ================\n";
        cout << "1. Cronologicamente por fecha (HeapSort)\n";
        cout << "2. Por canal y fecha (TimSort)\n";
        cout << "0. Volver\n";
        cout << "Opcion: ";
        int op = leerEnteroSeguro();
        if (op <= 0) return;
        cin.ignore();

        vector<Mensaje> vec = mensajes.aVector();
        if (op == 1) {
            if (!vec.empty()) {
                heapSort(vec, [](const Mensaje& a, const Mensaje& b) {
                    return a.fecha < b.fecha;
                    });
            }
            cout << "\n>> Mensajes ordenados cronologicamente (HeapSort):\n";
        }
        else if (op == 2) {
            if (!vec.empty()) {
                timSort(vec, [](const Mensaje& a, const Mensaje& b) {
                    if (a.idCanal != b.idCanal) return a.idCanal < b.idCanal;
                    return a.fecha < b.fecha;
                    });
            }
            cout << "\n>> Mensajes ordenados por canal y fecha (TimSort):\n";
        }
        else {
            cout << "Opcion invalida.\n";
            return;
        }

        for (int i = 0; i < (int)vec.size(); i++) {
            cout << "Msg#" << vec[i].id << " [Canal:" << vec[i].idCanal << ", Autor:" << vec[i].idAutor
                << "] " << vec[i].fecha << ": " << vec[i].contenido << "\n";
        }
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 9 Y 10: PERSISTENCIA EN ARCHIVOS .TXT
    // ------------------------------------------------------------------------
    void guardarDatos() {
        ofstream fU("usuarios.txt"), fC("canales.txt"), fM("mensajes.txt"),
            fA("amistades.txt"), fAct("actividad.txt"),
            fE("ediciones.txt"), fN("notificaciones.txt");

        for (const auto& u : usuarios.aVector()) {
            fU << u.id << "|" << u.nombre << "|" << u.email << "|" << u.estado << "|" << u.rol << "\n";
        }

        for (Canal* c : canales.aVector()) {
            fC << c->getId() << "|" << c->getNombre() << "|" << c->getTipo() << "|" << c->getCantidadMensajes() << "|";
            vector<int> accesos = c->getAccesos();
            for (int i = 0; i < (int)accesos.size(); i++) {
                if (i > 0) fC << ",";
                fC << accesos[i];
            }
            fC << "\n";
        }

        for (const auto& m : mensajes.aVector()) {
            fM << m.id << "|" << m.idAutor << "|" << m.idCanal << "|" << m.idPadre << "|"
                << m.tipoContenido << "|" << m.contenido << "|" << m.fecha << "\n";
        }

        for (const auto& am : amistades.aVector()) {
            fA << am.id << "|" << am.idUsuario1 << "|" << am.idUsuario2 << "\n";
        }

        for (const auto& ac : actividad.aVector()) {
            fAct << ac.id << "|" << ac.idUsuario << "|" << ac.fecha << "|" << ac.accion << "|" << ac.detalle << "\n";
        }

        // Guardar pila de ediciones desde el fondo hacia la cima para restaurarla en el mismo orden
        vector<Mensaje> listaEdiciones = ediciones.listarTodos(-1);
        for (int i = (int)listaEdiciones.size() - 1; i >= 0; i--) {
            const auto& e = listaEdiciones[i];
            fE << e.id << "|" << e.idAutor << "|" << e.idCanal << "|" << e.idPadre << "|"
                << e.tipoContenido << "|" << e.contenido << "|" << e.fecha << "\n";
        }

        for (const auto& n : notificaciones.listarTodos(-1)) {
            fN << n.id << "|" << n.idUsuario << "|" << n.idMensaje << "|" << n.tipo << "|" << (n.leida ? 1 : 0) << "\n";
        }

        cout << "\nOK: Datos guardados en usuarios.txt, canales.txt, mensajes.txt, amistades.txt, actividad.txt, ediciones.txt y notificaciones.txt\n";
    }

    void cargarDatos() {
        ifstream fU("usuarios.txt"), fC("canales.txt"), fM("mensajes.txt"),
            fA("amistades.txt"), fAct("actividad.txt"),
            fE("ediciones.txt"), fN("notificaciones.txt");
        if (!fU.is_open() || !fC.is_open() || !fM.is_open()) {
            cout << "No se encontraron archivos previos guardados. Use la opcion 9 primero.\n";
            return;
        }

        liberarCanales();
        usuarios.limpiar();
        indiceUsuarios.limpiar();
        mensajes.limpiar();
        hilos.limpiar();
        amistades.limpiar();
        actividad.limpiar();
        ediciones.limpiar();
        notificaciones.limpiar();

        int maxUserId = 0;
        int maxCanalId = 0;
        int maxMensajeId = 0;
        int maxAmistadId = 0;
        int maxActId = 0;
        int maxNotifId = 0;
        nextHiloId = 1;

        string linea;
        while (getline(fU, linea)) {
            if (linea.empty()) continue;
            auto p = separarCadena(linea, '|');
            if (p.size() >= 5) {
                int id = stoi(p[0]);
                Usuario u(id, p[1], p[2], p[3], p[4]);
                Usuario* ptrU = usuarios.insertarFinal(u);
                indiceUsuarios.insertar(id, ptrU);
                if (id > maxUserId) maxUserId = id;
            }
        }

        while (getline(fC, linea)) {
            if (linea.empty()) continue;
            auto p = separarCadena(linea, '|');
            if (p.size() >= 4) {
                int id = stoi(p[0]);
                Canal* c = nullptr;
                if (p[2] == "privado") {
                    vector<int> permitidos;
                    if (p.size() >= 5 && !p[4].empty()) {
                        auto ids = separarCadena(p[4], ',');
                        for (const auto& sId : ids) {
                            if (!sId.empty()) permitidos.push_back(stoi(sId));
                        }
                    }
                    if (permitidos.empty()) permitidos.push_back(1);
                    c = new CanalPrivado(id, p[1], stoi(p[3]), permitidos);
                }
                else {
                    c = new CanalPublico(id, p[1], stoi(p[3]));
                }
                canales.insertarFinal(c);
                indiceCanales.insertar(id, c);
                indiceCanalesNombre.insertar(c->getNombre(), c);
                if (id > maxCanalId) maxCanalId = id;
            }
        }

        while (getline(fM, linea)) {
            if (linea.empty()) continue;
            auto p = separarCadena(linea, '|');
            if (p.size() >= 7) {
                int id = stoi(p[0]);
                int padre = stoi(p[3]);
                mensajes.insertarFinal(Mensaje(id, stoi(p[1]), stoi(p[2]), padre, p[4], p[5], p[6]));
                if (padre > 0) {
                    hilos.insertarFinal(Hilo(nextHiloId++, padre));
                }
                if (id > maxMensajeId) maxMensajeId = id;
            }
        }

        if (fA.is_open()) {
            while (getline(fA, linea)) {
                if (linea.empty()) continue;
                auto p = separarCadena(linea, '|');
                if (p.size() >= 3) {
                    int id = stoi(p[0]);
                    amistades.insertarFinal(Amistad(id, stoi(p[1]), stoi(p[2])));
                    if (id > maxAmistadId) maxAmistadId = id;
                }
            }
        }

        if (fAct.is_open()) {
            while (getline(fAct, linea)) {
                if (linea.empty()) continue;
                auto p = separarCadena(linea, '|');
                if (p.size() >= 5) {
                    int id = stoi(p[0]);
                    actividad.insertarFinal(RegistroActividad(id, stoi(p[1]), p[2], p[3], p[4]));
                    if (id > maxActId) maxActId = id;
                }
            }
        }

        if (fE.is_open()) {
            while (getline(fE, linea)) {
                if (linea.empty()) continue;
                auto p = separarCadena(linea, '|');
                if (p.size() >= 7) {
                    ediciones.push(Mensaje(stoi(p[0]), stoi(p[1]), stoi(p[2]), stoi(p[3]), p[4], p[5], p[6]));
                }
            }
        }

        if (fN.is_open()) {
            while (getline(fN, linea)) {
                if (linea.empty()) continue;
                auto p = separarCadena(linea, '|');
                if (p.size() >= 5) {
                    int id = stoi(p[0]);
                    notificaciones.encolar(Notificacion(id, stoi(p[1]), stoi(p[2]), p[3], stoi(p[4]) != 0));
                    if (id > maxNotifId) maxNotifId = id;
                }
            }
        }

        nextUserId = maxUserId + 1;
        nextCanalId = maxCanalId + 1;
        nextMensajeId = maxMensajeId + 1;
        nextAmistadId = maxAmistadId + 1;
        nextActId = maxActId + 1;
        nextNotifId = maxNotifId + 1;

        reconstruirIndicesAVL();
        cout << "\nOK: Colecciones reconstruidas desde los archivos .txt.\n";
    }
    // ------------------------------------------------------------------------
    // OPCIÓN 11: RESUMEN GENERAL
    // ------------------------------------------------------------------------
    void resumenGeneral() {
        long total = (long)usuarios.getTamano() +
            (long)canales.getTamano() +
            (long)mensajes.getTamano() +
            (long)notificaciones.getTamano() +
            (long)ediciones.getTamano();

        auto admins = indiceUsuarios.filtrar([](Usuario* u) { return u->rol == "Admin"; });
        auto privados = indiceCanales.filtrar([](Canal* c) { return c->getTipo() == "privado"; });

        // Uso del metodo propio recursivo de ListaDoble
        int publicosRec = canales.contarSiRecursivo([](Canal* c) {
            return c->getTipo() == "publico";
            }, 2000);
        int respuestasRecientes = mensajes.contarSiRecursivo([](const Mensaje& m) {
            return m.idPadre > 0;
            }, 2000);

        cout << "\n================ ESTADO DEL SISTEMA ================\n";
        cout << "Usuarios registrados: " << usuarios.getTamano() << " (Admins: " << admins.size() << ")\n";
        cout << "Canales activos:      " << canales.getTamano() << " (Publicos: " << publicosRec
            << ", Privados: " << privados.size() << ")\n";
        cout << "Mensajes totales:     " << mensajes.getTamano()
            << " (Respuestas en ultimos 2000: " << respuestasRecientes << ")\n";
        cout << "Ediciones en pila:    " << ediciones.getTamano() << "\n";
        cout << "Notificaciones cola:  " << notificaciones.getTamano() << "\n";
        cout << "Total registros base: " << total << "\n";
        cout << "--- Metricas TablaHash (Funcion Hash Propia) ---\n";
        cout << fixed << setprecision(3);
        cout << "Hash Usuarios (ID)     -> Factor carga: " << indiceUsuarios.obtenerFactorCarga()
            << " | Colisiones: " << indiceUsuarios.contarColisiones() << "\n";
        cout << "Hash Canales (ID)      -> Factor carga: " << indiceCanales.obtenerFactorCarga()
            << " | Colisiones: " << indiceCanales.contarColisiones() << "\n";
        cout << "Hash Canales (Nombre)  -> Factor carga: " << indiceCanalesNombre.obtenerFactorCarga()
            << " | Colisiones: " << indiceCanalesNombre.contarColisiones() << "\n";

        cout << "--- Metricas de AVL y grafo ---\n";
        cout << "AVL Mensajes -> Nodos: " << arbolMensajesAVL.getTamano()
            << " | Altura: " << arbolMensajesAVL.getAltura()
            << " | Hojas: " << arbolMensajesAVL.contarHojas() << "\n";

        cout << "AVL Canales  -> Nodos: " << arbolCanalesAVL.getTamano()
            << " | Altura: " << arbolCanalesAVL.getAltura()
            << " | Hojas: " << arbolCanalesAVL.contarHojas() << "\n";

        int pesoMaximo = 0;
        int usuarioMasActivo = grafoInteracciones.obtenerVerticeMasActivo(pesoMaximo);
        cout << "Grafo -> Vertices: " << grafoInteracciones.getNumVertices()
            << " | Aristas: " << grafoInteracciones.getNumAristas();

        if (pesoMaximo > 0) {
            cout << " | Usuario mas activo: #" << usuarioMasActivo
                << " (peso saliente " << pesoMaximo << ")";
        }
        cout << "\n";
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 12: REGISTRO DE ACTIVIDAD
    // ------------------------------------------------------------------------
    void verRegistroActividad() {
        cout << "\n================ REGISTRO DE ACTIVIDAD ================\n";
        auto logs = actividad.filtrar([](const RegistroActividad&) { return true; }, -1, true);
        for (const auto& l : logs) {
            cout << "Log#" << l.id << " [" << l.fecha << "] Usuario:" << l.idUsuario
                << " -> " << l.accion << ": " << l.detalle << "\n";
        }
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 13: ARBOLES BALANCEADOS
    // ------------------------------------------------------------------------

    void menuArbolesAVL() {
        while (true) {
            cout << "\n================ ARBOLES BALANCEADOS (AVL) ================\n";
            cout << "AVL Mensajes -> Nodos: " << arbolMensajesAVL.getTamano()
                << " | Altura: " << arbolMensajesAVL.getAltura() << "\n";
            cout << "AVL Canales  -> Nodos: " << arbolCanalesAVL.getTamano()
                << " | Altura: " << arbolCanalesAVL.getAltura() << "\n";
            cout << "1. Buscar mensaje por ID\n";
            cout << "2. Buscar mensajes por rango de ID\n";
            cout << "3. Listar canales ordenados por ID\n";
            cout << "4. Filtrar canales privados\n";
            cout << "0. Volver\n";
            cout << "Opcion: ";

            int op = leerEnteroSeguro();
            if (!cin || op == 0) return;

            if (op == 1) {
                cout << "ID del mensaje: ";
                int id = leerEnteroSeguro();
                Mensaje* mensaje = arbolMensajesAVL.buscar(id);

                if (mensaje == nullptr) {
                    cout << "Mensaje #" << id << " no encontrado en el AVL.\n";
                }
                else {
                    cout << "Msg#" << mensaje->id << " [Canal:" << mensaje->idCanal
                        << ", Autor:" << mensaje->idAutor << "] " << mensaje->fecha
                        << ": " << mensaje->contenido << "\n";
                }
            }
            else if (op == 2) {
                cout << "ID minimo: ";
                int minimo = leerEnteroSeguro();
                cout << "ID maximo: ";
                int maximo = leerEnteroSeguro();

                if (minimo <= 0 || maximo < minimo) {
                    cout << "Rango invalido.\n";
                    continue;
                }

                auto resultados = arbolMensajesAVL.buscarRango(minimo, maximo);
                cout << "Mensajes encontrados: " << resultados.size() << "\n";
                int limite = min(20, static_cast<int>(resultados.size()));
                for (int i = 0; i < limite; ++i) {
                    const Mensaje& mensaje = resultados[i];
                    cout << "  Msg#" << mensaje.id << " [Autor:" << mensaje.idAutor
                        << "]: " << mensaje.contenido << "\n";
                }
            }
            else if (op == 3) {
                auto ordenados = arbolCanalesAVL.recorridoInOrden(25);
                for (Canal* canal : ordenados) {
                    cout << "  [" << canal->getId() << "] " << canal->getNombre()
                        << " (" << canal->getTipo() << ") - Msgs: "
                        << canal->getCantidadMensajes() << "\n";
                }
            }
            else if (op == 4) {
                auto privados = arbolCanalesAVL.filtrar(
                    [](Canal* canal) { return canal->getTipo() == "privado"; }, 20
                );
                for (Canal* canal : privados) {
                    cout << "  [" << canal->getId() << "] " << canal->getNombre()
                        << " - Msgs: " << canal->getCantidadMensajes() << "\n";
                }
            }
            else {
                cout << "Opcion invalida.\n";
            }
        }
    }

    // ------------------------------------------------------------------------
    // OPCIÓN 14: Interaccion con grafos
    // ------------------------------------------------------------------------

    void menuGrafoInteracciones() {
        while (true) {
            cout << "\n================ GRAFO DE INTERACCIONES ================\n";
            cout << "Vertices: " << grafoInteracciones.getNumVertices()
                << " | Aristas: " << grafoInteracciones.getNumAristas() << "\n";
            cout << "1. Registrar mencion o interaccion\n";
            cout << "2. Ver conexiones directas\n";
            cout << "3. Explorar la red con BFS\n";
            cout << "4. Verificar un camino con DFS\n";
            cout << "5. Ver el usuario mas activo\n";
            cout << "0. Volver\n";
            cout << "Opcion: ";

            int op = leerEnteroSeguro();
            if (!cin || op == 0) return;

            if (op == 1) {
                cout << "ID del usuario de origen: ";
                int origen = leerEnteroSeguro();
                cout << "ID del usuario de destino: ";
                int destino = leerEnteroSeguro();

                if (origen == destino || indiceUsuarios.buscar(origen) == nullptr ||
                    indiceUsuarios.buscar(destino) == nullptr) {
                    cout << "Los IDs deben pertenecer a dos usuarios distintos.\n";
                    continue;
                }

                grafoInteracciones.agregarArista(origen, destino, 1, "mencion", false);
                registrarLog(origen, "INTERACCION_GRAFO",
                    "Interaccion #" + to_string(origen) + " -> #" + to_string(destino));
                cout << "Interaccion registrada.\n";
            }
            else if (op == 2) {
                cout << "ID del usuario: ";
                int usuario = leerEnteroSeguro();

                auto vecinos = grafoInteracciones.obtenerVecinos(usuario);
                if (vecinos.empty()) {
                    cout << "El usuario no tiene interacciones salientes registradas.\n";
                }
                for (const auto& arista : vecinos) {
                    cout << "  -> Usuario #" << arista.destino << " [" << arista.etiqueta
                        << ", peso: " << arista.peso << "]\n";
                }
            }
            else if (op == 3) {
                cout << "ID del usuario inicial: ";
                int usuario = leerEnteroSeguro();
                cout << "Limite de usuarios a explorar: ";
                int limite = leerEnteroSeguro();

                if (limite <= 0 || indiceUsuarios.buscar(usuario) == nullptr) {
                    cout << "Ingresa un usuario valido y un limite mayor que cero.\n";
                    continue;
                }

                auto recorrido = grafoInteracciones.recorridoBFS(usuario, limite);
                cout << "Usuarios alcanzados (" << recorrido.size() << "):";
                for (int id : recorrido) {
                    cout << " #" << id;
                }
                cout << "\n";
            }
            else if (op == 4) {
                cout << "ID del usuario de origen: ";
                int origen = leerEnteroSeguro();
                cout << "ID del usuario de destino: ";
                int destino = leerEnteroSeguro();

                bool existe = grafoInteracciones.existeCaminoDFS(origen, destino);
                cout << (existe ? "Existe un camino" : "No existe un camino")
                    << " de #" << origen << " a #" << destino << ".\n";
            }
            else if (op == 5) {
                int pesoMaximo = 0;
                int id = grafoInteracciones.obtenerVerticeMasActivo(pesoMaximo);

                if (pesoMaximo == 0) {
                    cout << "El grafo aun no tiene interacciones.\n";
                }
                else {
                    Usuario** usuario = indiceUsuarios.buscar(id);
                    cout << "Usuario mas activo: #" << id;
                    if (usuario != nullptr) {
                        cout << " " << (*usuario)->nombre;
                    }
                    cout << " | Peso saliente: " << pesoMaximo << "\n";
                }
            }
            else {
                cout << "Opcion invalida.\n";
            }
        }
    }

    // ------------------------------------------------------------------------
    // MENÚ PRINCIPAL DEL SISTEMA
    // ------------------------------------------------------------------------
    void ejecutarMenuPrincipal() {
        int opcion = 0;
        do {
            cout << "\n==========================================================\n";
            cout << "|                   SLACK - UPC 2026-2                   |\n";
            cout << "==========================================================\n";
            cout << "|  ESPACIO DE TRABAJO                                    |\n";
            cout << "|    1. Canales                                          |\n";
            cout << "|    2. Usuarios                                         |\n";
            cout << "|  ACTIVIDAD                                             |\n";
            cout << "|    3. Mensajes e hilos                                 |\n";
            cout << "|    4. Historial de ediciones                           |\n";
            cout << "|    5. Notificaciones                                   |\n";
            cout << "|  CONSULTAS (ORDENAMIENTOS AVANZADOS)                   |\n";
            cout << "|    6. Ordenar canales (QuickSort / TimSort)            |\n";
            cout << "|    7. Ordenar usuarios (MergeSort / QuickSort)         |\n";
            cout << "|    8. Ordenar mensajes (HeapSort / TimSort)            |\n";
            cout << "|  DATOS                                                 |\n";
            cout << "|    9. Guardar datos                                    |\n";
            cout << "|   10. Cargar datos                                     |\n";
            cout << "|   11. Resumen general                                  |\n";
            cout << "|   12. Registro de actividad                            |\n";
            cout << "|   13. Consultar arboles balanceados(AVL)               |\n";
            cout << "|   14. Red de menciones e interacciones (grafo)         |\n";
            cout << "|    0. Salir                                            |\n";
            cout << "==========================================================\n";
            cout << "Selecciona una opcion: ";

            opcion = leerEnteroSeguro();
            if (!cin) return;
            if (opcion == -1) {
                cout << "Entrada invalida. Ingresa un numero.\n";
                continue;
            }

            switch (opcion) {
            case 1: menuCanales(); break;
            case 2: menuUsuarios(); break;
            case 3: menuMensajes(); break;
            case 4: menuEdiciones(); break;
            case 5: menuNotificaciones(); break;
            case 6: menuOrdenarCanales(); break;
            case 7: menuOrdenarUsuarios(); break;
            case 8: menuOrdenarMensajes(); break;
            case 9: guardarDatos(); break;
            case 10: cargarDatos(); break;
            case 11: resumenGeneral(); break;
            case 12: verRegistroActividad(); break;
            case 13: menuArbolesAVL(); break;
            case 14: menuGrafoInteracciones(); break;
            case 0: cout << "Saliendo de Slack - UPC 2026-2...\n"; break;
            default: cout << "Opcion invalida.\n"; break;
            }
        } while (opcion != 0);
    }
};
