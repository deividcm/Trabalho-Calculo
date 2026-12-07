#include <iostream>
#include <functional>
#include <cmath>
using namespace std;


/* Deixo pra Outro dia */
/*struct Node{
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
    


}*/

double acha_maior_constante(function<double(int)>* sequencias, int tam){
	double maior = 0;
	for(int i =0; i<tam ; i++){
		double novo = sequencias[i](1);
		if(novo > maior){
			maior = novo;
		}
	}
	return maior;
}

/*double sequencia_nao_convergente(int n){ 
    return 1.0/((n*10)+1000);
}
double sequencia_convergente(int n){
    return 1/pow(n, 1.5);
}*/
bool* verifica_convergencia(function<double(int)>* sequencias, int tam){
	double maior_constante = acha_maior_constante(sequencias, tam);
	function<double(int)> sequencia_nao_convergente = [&maior_constante](int n)->double {
        return maior_constante/((n*10)+1000);
    };
    function<double(int)> sequencia_convergente = [&maior_constante](int n)->double {
        return maior_constante/pow(n, 1.5);
    };
	
    bool* resultados = new bool[tam];
    double* somas = new double[tam];
    double soma_convergente = 0;
    double soma_nao_convergente = 0;
    for (int i =0; i < tam; i++){
        somas[i] = 0;
    }

    for (int n = 1; n <= 100000000; n++){
        soma_convergente += sequencia_convergente(n);
        soma_nao_convergente += sequencia_nao_convergente(n);
        for(int i = 0; i <tam; i++){
            somas[i] += sequencias[i](n);
        }
    }
    cout << "Serie convergente padrao: " << soma_convergente << endl;
    cout << "Serie nao convergente padrao: " << soma_nao_convergente << endl;

    for (int i = 0; i < tam; i++){
        cout << "Serie " << i << ": " << somas[i] << endl;
        if (somas[i] >= soma_nao_convergente){
            resultados[i] = false;
        }else if (somas[i] <= soma_convergente){
            resultados[i] = true;
        }else{
            cout << "Teste falhou para serie " << i << endl; 
        }
    }

    return resultados;
}


int main(){
    int tam = 3;
    function<double(int)>* sequencias =  new function<double(int)>[tam];
    
    sequencias[0] = [](int n)->double {
        return 1.0/pow(n, 5);
    };
    sequencias[1] = [](int n)->double {
        return 1.0/(n+10000);
    };
    sequencias[2] = [](int n)->double {
		return 1.0/(pow(n,2) + 2);
	};

    bool* resultados = verifica_convergencia(sequencias, tam);

    for(int i = 0; i < tam; i++){
        cout << "A serie " << i;
        if (resultados[i]){
            cout << " converge" << endl;
        }else{
            cout << " nao converge" << endl;
        }
        
    }
    return 0;
}