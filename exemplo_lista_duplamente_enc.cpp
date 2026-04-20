#include <iostream>
#include <cstdlib>
using namespace std;

class noh{
    friend class lista;
private:
    const int dado;
    noh* proximo;
    noh* anterior; 
public:
    noh(int d = 0);
};

noh::noh(int d) : dado(d) {
    proximo = nullptr;
    anterior = nullptr; 
}

class lista{
private:
    noh* primeiro;
    noh* ultimo;
    int tamanho;
    void removeTodos();
    void imprime_Reverso_Aux(noh* umNoh);
public:
    lista();
    lista(const lista& umaLista);
    lista& operator=(const lista& umaLista);
    void insere(int d);
    void insereInicio(int d);
    void insereFim(int d);
    void insere_na_posicao(int pos,int d);
    int procura(int valor);
    void imprime();
    void imprime_Reverso();
    bool vazia();
    void remove_Fim();
    void removeInicio();
};

lista::lista(){
    primeiro = nullptr;
    ultimo = nullptr;
    tamanho = 0;
}

lista::lista(const lista& umaLista){
    primeiro = nullptr;
    ultimo = nullptr;
    tamanho = 0;

    noh* aux = umaLista.primeiro;
    while(aux != NULL){
        insereFim(aux->dado);
        aux = aux->proximo;
    }
}

lista& lista::operator=(const lista& umaLista){
    removeTodos();

    noh* aux = umaLista.primeiro;
    while(aux != NULL){
        insereFim(aux->dado);
        aux = aux->proximo;
    }

    return *this;
}

void lista::removeTodos(){
    noh* aux = primeiro;
    noh* temp;

    while(aux != NULL){
        temp = aux;
        aux = aux->proximo;
        delete temp;
    }

    primeiro = nullptr;
    ultimo = nullptr;
    tamanho = 0;
}

void lista::insere(int d){
    insereFim(d);
}

void lista::insereInicio(int d){
    noh* novo = new noh(d);
    if(vazia()){
        primeiro = novo;
        ultimo = novo;
    } else {
        novo->proximo = primeiro;
        primeiro->anterior = novo; // 🔥 NOVO
        primeiro = novo;
    }
    tamanho++;
}

void lista::insereFim(int d){
    noh* novo = new noh(d);
    if(vazia()){
        primeiro = novo;
        ultimo = novo;
    } else {
        ultimo->proximo = novo;
        novo->anterior = ultimo; // 🔥 NOVO
        ultimo = novo;
    }
    tamanho++;
}

void lista::insere_na_posicao(int posicao, int dado){
    noh* novo = new noh(dado);
    if((posicao <= tamanho)&&(posicao >= 0)){
        if(vazia()){
            primeiro = novo;
            ultimo = novo;
        } else if(posicao == 0){
            novo->proximo = primeiro;
            primeiro->anterior = novo; // 🔥 NOVO
            primeiro = novo;
        } else if(posicao == tamanho){
            ultimo->proximo = novo;
            novo->anterior = ultimo; // 🔥 NOVO
            ultimo = novo;
        } else {
            noh* aux = primeiro;
            int posAux = 0;
            while(posAux < (posicao-1)){
                aux = aux->proximo;
                posAux++;
            }

            novo->proximo = aux->proximo;
            novo->anterior = aux; // 🔥 NOVO

            aux->proximo->anterior = novo; // 🔥 NOVO
            aux->proximo = novo;
        }
        tamanho++;
    } else {
        cerr << "Posicao inexistente" << endl;
        exit(EXIT_FAILURE);
    }
}

int lista::procura(int valor){
    noh* aux = primeiro;
    int posAux = 0;
    while((aux != NULL)&&(aux->dado != valor)){
        posAux++;
        aux = aux->proximo;
    }
    if(aux == NULL){
        posAux = -1;
   }
    return posAux;
}

void lista::imprime(){
    noh* aux = primeiro;
    while(aux != NULL){
        cout << aux->dado << " ";
        aux = aux->proximo;
    }
    cout << endl;
}

void lista::imprime_Reverso(){
    // 🔥 AGORA PODE FAZER SEM RECURSÃO
    noh* aux = ultimo;
    while(aux != NULL){
        cout << aux->dado << " ";
        aux = aux->anterior;
    }
    cout << endl;
}

void lista::removeInicio(){
    if(vazia()){
        cout << "Impossivel remover o inicio" << endl;
        exit(EXIT_FAILURE);
    }

    noh* removido = primeiro;
    primeiro = primeiro->proximo;

    if(primeiro != nullptr)
        primeiro->anterior = nullptr; // 🔥 NOVO

    delete removido;
    tamanho--;

    if(tamanho == 0){
        ultimo = NULL;
    }
}

void lista::remove_Fim(){
    if(vazia()){
        cout << "Impossivel remover no fim " << endl;
        exit(EXIT_FAILURE);
    }

    if(primeiro == ultimo){
        delete primeiro;
        primeiro = nullptr;
        ultimo = nullptr;
    } else {
        noh* removido = ultimo;
        ultimo = ultimo->anterior; // 🔥 NOVO
        ultimo->proximo = nullptr;
        delete removido;
    }

    tamanho--;
}

bool lista::vazia(){
    return(primeiro == NULL);
}
