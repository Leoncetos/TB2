#pragma once

#include <string>
#include <vector>
#include "Cola.h"
#include "Pila.h"

using namespace std;

template <typename T>
struct AristaGrafo {
    T destino;
    int peso;
    string etiqueta;
    AristaGrafo<T>* siguiente;
    AristaGrafo(T d, int p = 1, string etq = "mencion")
        : destino(d), peso(p), etiqueta(etq), siguiente(nullptr) {}
};

template <typename T>
struct VerticeGrafo {
    T dato;
    AristaGrafo<T>* listaAristas;
    VerticeGrafo<T>* siguiente;
    VerticeGrafo(T d) : dato(d), listaAristas(nullptr), siguiente(nullptr) {}
};

template <typename T>
class Grafo {
private:
    VerticeGrafo<T>* cabezaVertices;
    int numVertices;
    int numAristas;

    VerticeGrafo<T>* buscarVerticePtr(const T& v) const {
        VerticeGrafo<T>* actual = cabezaVertices;
        while (actual) {
            if (actual->dato == v) return actual;
            actual = actual->siguiente;
        }
        return nullptr;
    }

public:
    Grafo() : cabezaVertices(nullptr), numVertices(0), numAristas(0) {}
    ~Grafo() { limpiar(); }

    void limpiar() {
        VerticeGrafo<T>* vAct = cabezaVertices;
        while (vAct) {
            AristaGrafo<T>* aAct = vAct->listaAristas;
            while (aAct) {
                AristaGrafo<T>* tempA = aAct;
                aAct = aAct->siguiente;
                delete tempA;
            }
            VerticeGrafo<T>* tempV = vAct;
            vAct = vAct->siguiente;
            delete tempV;
        }
        cabezaVertices = nullptr;
        numVertices = 0;
        numAristas = 0;
    }

    VerticeGrafo<T>* agregarVertice(const T& v) {
        VerticeGrafo<T>* existe = buscarVerticePtr(v);
        if (existe) return existe;
        VerticeGrafo<T>* nuevo = new VerticeGrafo<T>(v);
        nuevo->siguiente = cabezaVertices;
        cabezaVertices = nuevo;
        numVertices++;
        return nuevo;
    }

    void agregarArista(const T& origen, const T& destino, int peso = 1, const string& etiqueta = "mencion", bool bidireccional = false) {
        VerticeGrafo<T>* vOrig = agregarVertice(origen);
        VerticeGrafo<T>* vDest = agregarVertice(destino);

        
        AristaGrafo<T>* ar = vOrig->listaAristas;
        while (ar) {
            if (ar->destino == destino && ar->etiqueta == etiqueta) {
                ar->peso += peso;
                if (bidireccional) {
                    AristaGrafo<T>* arInv = vDest->listaAristas;
                    while (arInv) {
                        if (arInv->destino == origen && arInv->etiqueta == etiqueta) {
                            arInv->peso += peso;
                            break;
                        }
                        arInv = arInv->siguiente;
                    }
                }
                return;
            }
            ar = ar->siguiente;
        }

        AristaGrafo<T>* nueva = new AristaGrafo<T>(destino, peso, etiqueta);
        nueva->siguiente = vOrig->listaAristas;
        vOrig->listaAristas = nueva;
        numAristas++;

        if (bidireccional) {
            AristaGrafo<T>* nuevaInv = new AristaGrafo<T>(origen, peso, etiqueta);
            nuevaInv->siguiente = vDest->listaAristas;
            vDest->listaAristas = nuevaInv;
            numAristas++;
        }
    }

    // Metodo adicional 1: Obtener vecinos directos de un vertice
    vector<AristaGrafo<T>> obtenerVecinos(const T& v) const {
        vector<AristaGrafo<T>> vecinos;
        VerticeGrafo<T>* vPtr = buscarVerticePtr(v);
        if (!vPtr) return vecinos;
        AristaGrafo<T>* ar = vPtr->listaAristas;
        while (ar) {
            vecinos.push_back(*ar);
            ar = ar->siguiente;
        }
        return vecinos;
    }

    // Metodo adicional 2: Recorrido en anchura (BFS) reutilizando Cola<T> de clase
    vector<T> recorridoBFS(const T& inicio, int maxNodos = 30) const {
        vector<T> visitados;
        if (!buscarVerticePtr(inicio)) return visitados;

        Cola<T> colaBFS;
        colaBFS.encolar(inicio);
        visitados.push_back(inicio);

        while (!colaBFS.estaVacia() && (int)visitados.size() < maxNodos) {
            T actual = colaBFS.obtenerFrente();
            colaBFS.desencolar();

            VerticeGrafo<T>* vPtr = buscarVerticePtr(actual);
            if (!vPtr) continue;
            AristaGrafo<T>* ar = vPtr->listaAristas;
            while (ar && (int)visitados.size() < maxNodos) {
                bool yaVisitado = false;
                for (const auto& x : visitados) {
                    if (x == ar->destino) {
                        yaVisitado = true;
                        break;
                    }
                }
                if (!yaVisitado) {
                    visitados.push_back(ar->destino);
                    colaBFS.encolar(ar->destino);
                }
                ar = ar->siguiente;
            }
        }
        return visitados;
    }

    // Metodo adicional 3: Verificar camino entre dos vertices mediante DFS reutilizando Pila<T> de clase
    bool existeCaminoDFS(const T& origen, const T& destino) const {
        if (!buscarVerticePtr(origen) || !buscarVerticePtr(destino)) return false;
        if (origen == destino) return true;

        vector<T> visitados;
        Pila<T> pilaDFS;
        pilaDFS.push(origen);

        while (!pilaDFS.estaVacia()) {
            T actual = pilaDFS.top();
            pilaDFS.pop();
            if (actual == destino) return true;

            bool yaVisitado = false;
            for (const auto& x : visitados) {
                if (x == actual) {
                    yaVisitado = true;
                    break;
                }
            }
            if (!yaVisitado) {
                visitados.push_back(actual);
                VerticeGrafo<T>* vPtr = buscarVerticePtr(actual);
                if (!vPtr) continue;
                AristaGrafo<T>* ar = vPtr->listaAristas;
                while (ar) {
                    pilaDFS.push(ar->destino);
                    ar = ar->siguiente;
                }
            }
        }
        return false;
    }

    // Metodo adicional 4: Vertice con mayor suma de pesos de interacciones salientes
    T obtenerVerticeMasActivo(int& pesoMaxOut) const {
        pesoMaxOut = 0;
        T mejor = T();
        VerticeGrafo<T>* vAct = cabezaVertices;
        while (vAct) {
            int suma = 0;
            AristaGrafo<T>* ar = vAct->listaAristas;
            while (ar) {
                suma += ar->peso;
                ar = ar->siguiente;
            }
            if (suma > pesoMaxOut) {
                pesoMaxOut = suma;
                mejor = vAct->dato;
            }
            vAct = vAct->siguiente;
        }
        return mejor;
    }

    int getNumVertices() const { return numVertices; }
    int getNumAristas() const { return numAristas; }
};