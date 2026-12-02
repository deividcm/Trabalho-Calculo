#include <iostream>
#include <string>
using namespace std;



struct Node{
	string elemento{};	
	
	
	Node* esq = nullptr;
	Node* dir = nullptr;
};

Node* monta_arvore(string serie, int& i){
    Node* atual = new Node();
    
    if (serie[i] == '['){
        i++;
        atual->esq = monta_arvore(serie, i);
    }
    if (serie[i]  == '('){
        i++;
        while(serie[i] != ')'){
            atual->elemento += atual->elemento + serie[i];
            i++;
        }
        i++;
    }
    


}


int main(){
    string serie = "";

    cout << "Informe a serie" << endl;
    cin >> serie;
    

    return 0;
}