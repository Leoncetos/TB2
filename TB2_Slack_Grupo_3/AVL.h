#pragma once
template <typename K, typename V>
struct NodoAVL {
    K clave;
    V valor;
    int altura;
    NodoAVL<K, V>* izq;
    NodoAVL<K, V>* der;
    NodoAVL(K c, V v) : clave(c), valor(v), altura(1), izq(nullptr), der(nullptr) {}
};