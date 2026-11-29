template <typename K, typename V>
struct NodoAVL {
    K clave;
    V valor;
    int altura;
    NodoAVL<K, V>* izq;
    NodoAVL<K, V>* der;
    NodoAVL(K c, V v) : clave(c), valor(v), altura(1), izq(nullptr), der(nullptr) {}
};

template <typename K, typename V>
class ArbolAVL {
private:
    NodoAVL<K, V>* raiz;
    int tamano;

    int alturaNodo(NodoAVL<K, V>* nodo) const {
        return nodo ? nodo->altura : 0;
    }

    int factorBalance(NodoAVL<K, V>* nodo) const {
        return nodo ? alturaNodo(nodo->izq) - alturaNodo(nodo->der) : 0;
    }

    NodoAVL<K, V>* rotacionDerecha(NodoAVL<K, V>* y) {
        NodoAVL<K, V>* x = y->izq;
        NodoAVL<K, V>* T2 = x->der;
        x->der = y;
        y->izq = T2;
        y->altura = max(alturaNodo(y->izq), alturaNodo(y->der)) + 1;
        x->altura = max(alturaNodo(x->izq), alturaNodo(x->der)) + 1;
        return x;
    }

    NodoAVL<K, V>* rotacionIzquierda(NodoAVL<K, V>* x) {
        NodoAVL<K, V>* y = x->der;
        NodoAVL<K, V>* T2 = y->izq;
        y->izq = x;
        x->der = T2;
        x->altura = max(alturaNodo(x->izq), alturaNodo(x->der)) + 1;
        y->altura = max(alturaNodo(y->izq), alturaNodo(y->der)) + 1;
        return y;
    }

    NodoAVL<K, V>* insertarRec(NodoAVL<K, V>* nodo, const K& clave, const V& valor) {
        if (!nodo) {
            tamano++;
            return new NodoAVL<K, V>(clave, valor);
        }
        if (clave < nodo->clave) {
            nodo->izq = insertarRec(nodo->izq, clave, valor);
        }
        else if (clave > nodo->clave) {
            nodo->der = insertarRec(nodo->der, clave, valor);
        }
        else {
            nodo->valor = valor;
            return nodo;
        }

        nodo->altura = 1 + max(alturaNodo(nodo->izq), alturaNodo(nodo->der));
        int fb = factorBalance(nodo);

        if (fb > 1 && clave < nodo->izq->clave) return rotacionDerecha(nodo);
        if (fb < -1 && clave > nodo->der->clave) return rotacionIzquierda(nodo);
        if (fb > 1 && clave > nodo->izq->clave) {
            nodo->izq = rotacionIzquierda(nodo->izq);
            return rotacionDerecha(nodo);
        }
        if (fb < -1 && clave < nodo->der->clave) {
            nodo->der = rotacionDerecha(nodo->der);
            return rotacionIzquierda(nodo);
        }
        return nodo;
    }

    NodoAVL<K, V>* nodoMinimo(NodoAVL<K, V>* nodo) const {
        NodoAVL<K, V>* actual = nodo;
        while (actual && actual->izq) actual = actual->izq;
        return actual;
    }

    NodoAVL<K, V>* eliminarRec(NodoAVL<K, V>* nodo, const K& clave, bool& eliminado) {
        if (!nodo) return nullptr;

        if (clave < nodo->clave) {
            nodo->izq = eliminarRec(nodo->izq, clave, eliminado);
        }
        else if (clave > nodo->clave) {
            nodo->der = eliminarRec(nodo->der, clave, eliminado);
        }
        else {
            eliminado = true;
            if (!nodo->izq || !nodo->der) {
                NodoAVL<K, V>* temp = nodo->izq ? nodo->izq : nodo->der;
                if (!temp) {
                    temp = nodo;
                    nodo = nullptr;
                }
                else {
                    *nodo = *temp;
                }
                delete temp;
                tamano--;
            }
            else {
                NodoAVL<K, V>* temp = nodoMinimo(nodo->der);
                nodo->clave = temp->clave;
                nodo->valor = temp->valor;
                bool dummy = false;
                nodo->der = eliminarRec(nodo->der, temp->clave, dummy);
            }
        }

        if (!nodo) return nullptr;

        nodo->altura = 1 + max(alturaNodo(nodo->izq), alturaNodo(nodo->der));
        int fb = factorBalance(nodo);

        if (fb > 1 && factorBalance(nodo->izq) >= 0) return rotacionDerecha(nodo);
        if (fb > 1 && factorBalance(nodo->izq) < 0) {
            nodo->izq = rotacionIzquierda(nodo->izq);
            return rotacionDerecha(nodo);
        }
        if (fb < -1 && factorBalance(nodo->der) <= 0) return rotacionIzquierda(nodo);
        if (fb < -1 && factorBalance(nodo->der) > 0) {
            nodo->der = rotacionDerecha(nodo->der);
            return rotacionIzquierda(nodo);
        }
        return nodo;
    }

    V* buscarRec(NodoAVL<K, V>* nodo, const K& clave) const {
        if (!nodo) return nullptr;
        if (clave == nodo->clave) return &(nodo->valor);
        if (clave < nodo->clave) return buscarRec(nodo->izq, clave);
        return buscarRec(nodo->der, clave);
    }

    void inOrdenRec(NodoAVL<K, V>* nodo, vector<V>& res, int limite) const {
        if (!nodo || (limite > 0 && (int)res.size() >= limite)) return;
        inOrdenRec(nodo->izq, res, limite);
        if (limite < 0 || (int)res.size() < limite) res.push_back(nodo->valor);
        inOrdenRec(nodo->der, res, limite);
    }

    template <typename Predicado>
    void filtrarRec(NodoAVL<K, V>* nodo, Predicado pred, vector<V>& res, int limite) const {
        if (!nodo || (limite > 0 && (int)res.size() >= limite)) return;
        filtrarRec(nodo->izq, pred, res, limite);
        if ((limite < 0 || (int)res.size() < limite) && pred(nodo->valor)) {
            res.push_back(nodo->valor);
        }
        filtrarRec(nodo->der, pred, res, limite);
    }

    void buscarRangoRec(NodoAVL<K, V>* nodo, const K& minK, const K& maxK, vector<V>& res) const {
        if (!nodo) return;
        if (minK < nodo->clave) buscarRangoRec(nodo->izq, minK, maxK, res);
        if (nodo->clave >= minK && nodo->clave <= maxK) res.push_back(nodo->valor);
        if (maxK > nodo->clave) buscarRangoRec(nodo->der, minK, maxK, res);
    }

    int contarHojasRec(NodoAVL<K, V>* nodo) const {
        if (!nodo) return 0;
        if (!nodo->izq && !nodo->der) return 1;
        return contarHojasRec(nodo->izq) + contarHojasRec(nodo->der);
    }

    void limpiarRec(NodoAVL<K, V>* nodo) {
        if (!nodo) return;
        limpiarRec(nodo->izq);
        limpiarRec(nodo->der);
        delete nodo;
    }

public:
    ArbolAVL() : raiz(nullptr), tamano(0) {}
    ~ArbolAVL() { limpiar(); }

    void limpiar() {
        limpiarRec(raiz);
        raiz = nullptr;
        tamano = 0;
    }

    void insertar(const K& clave, const V& valor) {
        raiz = insertarRec(raiz, clave, valor);
    }

    bool eliminar(const K& clave) {
        bool eliminado = false;
        raiz = eliminarRec(raiz, clave, eliminado);
        return eliminado;
    }

    V* buscar(const K& clave) const {
        return buscarRec(raiz, clave);
    }

    vector<V> recorridoInOrden(int limite = 50) const {
        vector<V> res;
        inOrdenRec(raiz, res, limite);
        return res;
    }

    template <typename Predicado>
    vector<V> filtrar(Predicado pred, int limite = 50) const {
        vector<V> res;
        filtrarRec(raiz, pred, res, limite);
        return res;
    }

    vector<V> buscarRango(const K& minK, const K& maxK) const {
        vector<V> res;
        buscarRangoRec(raiz, minK, maxK, res);
        return res;
    }

    int contarHojas() const {
        return contarHojasRec(raiz);
    }

    int getAltura() const { return alturaNodo(raiz); }
    int getTamano() const { return tamano; }
};