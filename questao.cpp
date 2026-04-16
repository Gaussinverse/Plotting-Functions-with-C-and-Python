#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip> // Para formatar a saída decimal

using namespace std;


struct No {
    double Info; 
    No *Lig;
};

typedef No *NoPtr;

struct Fila {
    NoPtr Com;
    int Nro;
    NoPtr Fim;
};

void IniciaFila(Fila& F) {
    F.Nro = 0;
    F.Com = nullptr;
    F.Fim = nullptr;
}

// Inserção ajustada para receber double
void InsereFila(Fila& F, double Valor) {
    NoPtr P = new No;
    P->Info = Valor;
    P->Lig = nullptr;
    
    if (F.Nro == 0) {
        F.Com = P;
        F.Fim = P;
    } else {
        F.Fim->Lig = P;
        F.Fim = P;
    }
    F.Nro++;
}

//FUNÇÃO MULTIMODAl
double modalfunction(double x, double y) {
 
    return pow(x, 2) + pow(y, 2) - cos(18.0 * x) - cos(18.0 * y);
}

int main() {
   
    ifstream arquivoEntrada("arq_origem.txt");
    ofstream arquivoSaida("arq_destino.txt");

    if (!arquivoEntrada.is_open()) {
        cerr << "Erro ao abrir arq_origem.txt" << endl;
        return 1;
    }
    if (!arquivoSaida.is_open()) {
        cerr << "Erro ao criar arq_destino.txt" << endl;
        return 1;
    }

   
    arquivoSaida << fixed << setprecision(6); 

    Fila FilaX, FilaY;
    IniciaFila(FilaX);
    IniciaFila(FilaY);
    
    double tempX, tempY;
    
    while (arquivoEntrada >> tempX >> tempY) {
        InsereFila(FilaX, tempX);
        InsereFila(FilaY, tempY);
    }
    
   
    arquivoEntrada.close(); 

    cout << "Dados carregados. Processando combinacoes..." << endl;

  
    
    NoPtr atualX = FilaX.Com; 

    while (atualX != nullptr) {
        
        NoPtr atualY = FilaY.Com; 
        
        while (atualY != nullptr) {
            
            double xVal = atualX->Info;
            double yVal = atualY->Info;
            
            
            double z = modalfunction(xVal, yVal);

           
            arquivoSaida << xVal << " " << yVal << " " << z << endl;

            // Avança para o próximo Y
            atualY = atualY->Lig;
        }

        // Avança para o próximo X
        atualX = atualX->Lig;
    }

    // fechar arquivos depois da finalização do programa é sempre uma boa pratica, tanto para nao acumular processos abertos como para evitar futuros crashs de memoria
    arquivoSaida.close();
    cout << "Processamento concluido! Verifique 'arq_destino.txt'." << endl;

    return 0;
}