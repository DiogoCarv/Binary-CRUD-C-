#include <bits/stdc++.h>
#include "Utilitaria.h"
#include <iomanip>
#include <limits>

using namespace std;

struct produto
{
    int id;
    char nome[51];
    int quantidade;
    float preco;
    bool valido;
};

void menuprincipal();

void menucadastrar(fstream &file, string nomearquivo);
void menuconsultar(fstream &file, string nomearquivo);
void menuexclusao(fstream &file, string nomearquivo);
void menuatualizacao(fstream &file, string nomearquivo);
void menuconsultaespecifica(fstream &file, string nomearquivo);
void menulimpar(fstream &file, string nomearquivo);

void cadastrar(fstream &file, string nomearquivo);
void mostrartudo(fstream &file, string nomearquivo);
void pesquisa(fstream &file, string nomearquivo);
void excluir(fstream &file, string nomearquivo);
void limpar(fstream &file, string nomearquivo);
void esvaziar(fstream &file, string nomearquivo);
void atualizar(fstream &file, string nomearquivo);

void automatizarCadastros(fstream &file, string nomearquivo);
void automatizarConsulta(fstream &file, string nomearquivo);
void automatizarExclusao(fstream &file, string nomearquivo);

int descobrirProximoId(fstream &file);

int main() {
    srand(time(NULL));
    int opcao;
    bool saiu = false;

    string nomearquivo;

    Utilitaria::limparTela();

    cout << endl << endl << "============================" << endl;
    cout << endl << "BEM-VINDO AO SISTEMA" << endl ;
    cout << endl << "============================" << endl << endl;

    cout << endl << "O nome do arquivo (com extensao .dat ou .bin): " << endl;
    cin >> nomearquivo;
    cout << endl;

    cout << "----------------------------" << endl;

    fstream file(nomearquivo, ios::in | ios::out | ios::binary);

    if(file.is_open()){
        cout << endl << "Arquivo aberto com sucesso!" << endl;
        saiu = false;
        system("pause");

        cout << endl << "----------------------------" << endl;
    }else{
        cout << endl << "Erro ao tentar abrir o arquivo ou arquivo inexistente!" << endl;

        cout << endl << "----------------------------" << endl;

        cout << endl << "Criando o arquivo!" << endl;

        ofstream criar(nomearquivo, ios::binary | ios::out);
        criar.close();
        saiu = true;

        file.open(nomearquivo, ios::in | ios::out | ios::binary);

        if(file.is_open()){
            cout << endl << "Arquivo aberto com sucesso!" << endl;
            saiu = false;
        }else{
            cout << endl << "Erro ao tentar abrir o arquivo!" << endl;
            saiu = true;
        }

        cout << endl << "----------------------------" << endl << endl;

        system("pause");
    }

    file.seekg(0, ios::beg);

    while(saiu == false){
        Utilitaria::limparTela();
        menuprincipal();

        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << endl;

        switch (opcao) {
            case 1:
                Utilitaria::limparTela();
                menucadastrar(file, nomearquivo);
                break;
            case 2:
                Utilitaria::limparTela();
                menuconsultar(file, nomearquivo);
                break;
            case 3:
                Utilitaria::limparTela();
                menuexclusao(file, nomearquivo);
                break;
            case 4:
                Utilitaria::limparTela();
                menuatualizacao(file, nomearquivo);
                break;
            case 5:
                Utilitaria::limparTela();
                menulimpar(file, nomearquivo);
                break;
            case 6:
                Utilitaria::limparTela();
                cout << "Saindo do programa!" << endl;
                saiu = true;
                break;
            default:
                Utilitaria::limparTela();
                cout << "Opcao invalida! Tente novamente" << endl << endl;
                cout << endl;
        }
    }

    if(file.is_open()){
        file.close();
    }

    return 0;
}

void cadastrar(fstream &file, string nomearquivo){
    Utilitaria::limparTela();
    produto novo;

    file.clear();

    novo.id = descobrirProximoId(file);

    file.clear();
    file.seekp(0, ios::end);

    cout << endl << "============================" << endl;
    cout << endl << "CADASTRO" << endl ;
    cout << endl << "============================" << endl << endl;

    cout << endl << "ID do novo cadastro: " << novo.id << endl;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << endl << "Nome do produto: ";
    cin.getline(novo.nome, 51);

    cout << endl << "Quantidade: ";
    cin >> novo.quantidade;
    cin.ignore();

    cout << endl << "Preco: ";
    cin >> novo.preco;
    cin.ignore();

    cout << endl << "Valido (1 para Sim, 0 para Nao): ";
    cin>> novo.valido;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    file.clear();

    file.seekp(0, ios::end);
    file.write(reinterpret_cast<char*> (&novo), sizeof(novo));

    file.flush();

    cout << endl << endl << "----------------------------" << endl;

    if (file.good()) {
        cout << endl << "Produto cadastrado com sucesso!" << endl;
    } else {
        cout << endl << "Erro ao gravar no arquivo!" << endl;
    }

    cout << endl << "============================" << endl << endl;

    system("pause");
}

void automatizarCadastros(fstream &file, string nomearquivo){
    Utilitaria::limparTela();

    produto novo;
    int quantidadeDesejada = 0;

    file.clear();

    int proximoId = descobrirProximoId(file);

    file.clear();
    file.seekp(0, ios::end);

    cout << endl << "============================" << endl << endl;
    cout << "CADASTRO AUTOMATICO" << endl << endl;
    cout << "============================" << endl << endl;

    cout << "Indique a quantidade de cadastros automaticos: ";
    cin >> quantidadeDesejada;

    for (int i = 0; i < quantidadeDesejada; i++) {
        novo.id = proximoId++;
        
        string nomeGerado = "Prod_Auto_" + to_string(novo.id);
        
        memset(novo.nome, 0, sizeof(novo.nome));
        strncpy(novo.nome, nomeGerado.c_str(), 50);

        novo.quantidade = (rand() % 100) + 1;

        novo.preco = (float)(rand() % 500 + 1) + (float)(rand() % 100) / 100.0;

        novo.valido = (rand() % 2 == 0);

        file.clear();

        file.seekp(0, ios::end);
        file.write(reinterpret_cast<char*>(&novo), sizeof(produto));

        file.flush();
    }

    if (file.good()) {
        cout << endl << "----------------------------" << endl;
        cout << quantidadeDesejada << " produtos gerados com sucesso!" << endl;
        cout << "Proximo ID disponivel: " << proximoId << endl;
        cout << endl << "----------------------------" << endl << endl;
    } else {
        cout << endl << "Erro critico ao gravar no arquivo!" << endl;
        cout << endl << "----------------------------" << endl << endl;
    }

    system("pause");
}

void atualizar(fstream &file, string nomearquivo){
    Utilitaria::limparTela();

    cout << endl << "============================" << endl;
    cout << endl << "ATUALIZAR PRODUTO" << endl ;
    cout << endl << "============================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    bool encontrou = false;
    produto pesquisa;
    int idpesquisa;

    file.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    file.seekg(0, ios::beg);

    cout << "Qual o id do produto a ser atualizado: ";
    cin >> idpesquisa;
    cin.ignore();
    cout << endl;

    cout << endl << "----------------------------" << endl << endl;

    while (file.read(reinterpret_cast<char*>(&pesquisa), sizeof(produto))) {

        if(pesquisa.id == idpesquisa){
            cout << "ID: " << pesquisa.id;
            cout << endl << endl << "----------------------------" << endl;

            cout << endl << "DADOS ANTIGOS" << endl ;

            cout << endl << "----------------------------" << endl;

            cout << endl << "Nome: " << pesquisa.nome;
            cout << endl << "Preco: " << fixed << setprecision(2) << pesquisa.preco;
            cout << endl << "Valido: " << (pesquisa.valido ? "Sim" : "Nao (Excluido)");


            cout << endl << endl << "----------------------------" << endl << endl;

            cout << endl << "DADOS NOVOS" << endl ;

            cout << endl << "----------------------------" << endl;

            cout << endl << "Novo nome: ";
            cin.getline(pesquisa.nome, 50);

            cout << endl << "Novo preco: ";
            cin >> pesquisa.preco;
            cin.ignore();

            cout << endl << "Valido (1 para Sim, 0 para Nao): ";
            cin>> pesquisa.valido;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << endl << endl << "----------------------------" << endl << endl;

            file.clear();

            file.seekp((long)file.tellg() - sizeof(produto), ios::beg);
            file.write(reinterpret_cast<char*>(&pesquisa), sizeof(produto));

            file.flush();

            encontrou = true;

            if (file.good()) {
                cout << "Registro atualizado/excluido com sucesso no disco!" << endl << endl;
            } else {
                cout << "Erro grave! Falha ao modificar o arquivo fisico." << endl << endl;
            }

            break;
        }

    }

    if (encontrou == false) {
        cout << "Produto nao encontrado." << endl;
    }

    cout << "============================" << endl << endl;

    system("pause");
}

void limpar(fstream &file, string nomearquivo){
    Utilitaria::limparTela();

    cout << endl << "============================" << endl;
    cout << endl << "LIMPAR LISTA DE PRODUTOS" << endl ;
    cout << endl << "============================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    produto registro;

    int mantidos = 0;
    int removidos = 0;

    string arqtemporario = "temp.dat";

    ofstream temp(arqtemporario, ios::binary | ios::out);

    if(!temp.is_open()){
        cout << endl << "Erro critico: Nao foi possivel criar o arquivo temporario!" << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }

    file.clear();
    file.seekg(0, ios::beg);

    cout << "Processando limpeza fisica dos dados..." << endl;

    while (file.read(reinterpret_cast<char*>(&registro), sizeof(produto))) {
        if (registro.valido) {
            temp.write(reinterpret_cast<char*>(&registro), sizeof(produto));
            mantidos++;
        } else {
            removidos++;
        }
    }

    temp.flush();

    if (!temp.good()) {
        cout << endl << "ERRO CRITICO: Falha de integridade ao gravar no temporario!" << endl;
        cout << "A operacao foi cancelada para evitar perda de dados." << endl;
        cout << endl << "----------------------------" << endl << endl;
        temp.close();
        remove(arqtemporario.c_str());
        system("pause");
        return;
    }

    temp.close();
    file.close();

    if (remove(nomearquivo.c_str()) == 0) {
        if (rename(arqtemporario.c_str(), nomearquivo.c_str()) == 0) {
            cout << endl << "Limpeza concluida com sucesso!" << endl;
            cout << "Produtos mantidos: " << mantidos << endl;
            cout << "Espaco liberado (removidos): " << removidos << endl;
            cout << endl << "----------------------------" << endl << endl;
        } else {
            cout << "Erro grave: Nao foi possivel renomear o arquivo temporario!" << endl;
            cout << endl << "----------------------------" << endl << endl;
        }
    } else {
        cout << "Erro grave: Nao foi possivel remover o arquivo original!" << endl;
        cout << endl << "----------------------------" << endl << endl;
    }

    file.open(nomearquivo, ios::in | ios::out | ios::binary);

    if(!file.is_open()){
        cout << endl << "Erro ao tentar reabrir o arquivo principal!" << endl;
        cout << endl << "----------------------------" << endl << endl;
    }

    system("pause");
}

void esvaziar(fstream &file, string nomeArquivo) {
    Utilitaria::limparTela();

    char confirma;

    cout << endl << "=======================================" << endl << endl;
    cout << "ESVAZIAR ARQUIVO" << endl << endl;
    cout << "=======================================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    cout << endl << "AVISO: Isso apagara TODOS os dados permanentemente!" << endl << endl;
    cout << "=======================================" << endl;

    cout << endl << "[1] - confirmar" << endl;
    cout << "[2] - rejeitar" << endl;

    cout << endl << "----------------------------" << endl << endl;

    cin >> confirma;

    if (confirma == '1') {

        file.close();

        ofstream temp(nomeArquivo, ios::binary | ios::trunc);
        temp.close();

        file.open(nomeArquivo, ios::in | ios::out | ios::binary);

        if (file.is_open() && file.good()) {
            cout << endl << "Arquivo esvaziado com sucesso!" << endl;
        } else {
            cout << endl << "Erro critico ao tentar restaurar o arquivo vazio!" << endl;
        }

    }else {
        cout << endl << "Operacao cancelada." << endl;
    }

    cout << endl << "=======================================" << endl << endl;
    system("pause");
}

void excluir(fstream &file, string nomearquivo){
    Utilitaria::limparTela();

    bool encontrou = false;
    produto excluido;
    int idexcluido;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << endl << "============================" << endl;
    cout << endl << "EXCLUIR PRODUTO" << endl ;
    cout << endl << "============================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    cout << "Qual o id do produto a ser excluido: ";
    cin >> idexcluido;
    cout << endl;

    cout << endl << "----------------------------" << endl << endl;

    while (file.read(reinterpret_cast<char*>(&excluido), sizeof(produto))) {

        if(excluido.id == idexcluido){

            if(excluido.valido == false){
                cout << "Produto já estava excluido." << endl << endl;
                encontrou = true;
                break;
            }

            encontrou = true;
            excluido.valido = false;

            file.clear();

            file.seekp((long)file.tellg() - sizeof(produto), ios::beg);
            file.write(reinterpret_cast<char*>(&excluido), sizeof(produto));

            file.flush();

            if (file.good()) {
                cout << "Produto encontrado e excluido com sucesso no disco!" << endl << endl;
            } else {
                cout << "Erro grave! Falha ao marcar a exclusao no arquivo fisico." << endl << endl;
            }

            break;
        }

    }

    if (encontrou == false) {
        cout << "Produto nao encontrado." << endl << endl;
    }

    cout << "============================" << endl << endl;
    system("pause");
}

void automatizarExclusao(fstream &file, string nomearquivo){
    Utilitaria::limparTela();

    produto excluir;

    int excluidos = 0;
    int qtdeexcluir = 0;

    cout << endl << "============================" << endl;
    cout << endl << "MENU EXCLUSAO AUTOMATICA" << endl ;
    cout << endl << "============================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    cout << "Qual a quantidade de produtos a serem excluidos: ";
    cin >> qtdeexcluir;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << endl;

    cout << endl << "----------------------------" << endl << endl;

    while (file.read(reinterpret_cast<char*>(&excluir), sizeof(produto)) && excluidos < qtdeexcluir) {
        if (excluir.valido == true) {
            excluir.valido = false;

            file.clear();
            
            file.seekp((long)file.tellg() - sizeof(produto), ios::beg);
            file.write(reinterpret_cast<char*>(&excluir), sizeof(produto));

            file.flush();
            
            file.seekg(file.tellp(), ios::beg); 
            
            if (file.good()) {
                cout << "Produto ID: " << excluir.id << " marcado como excluido." << endl;
                excluidos++;
            } else {
                cout << "Erro ao excluir fisicamente o ID: " << excluir.id << endl;
            }

            cout << endl << "----------------------------" << endl << endl;
        }
    }

    if (excluidos < qtdeexcluir) {
        cout << endl << "Aviso! Apenas " << excluidos << " registros validos foram encontrados para exclusao." << endl;
        cout << endl << "----------------------------" << endl << endl;
    } else {
        cout << endl << "Sucesso! " << excluidos << " registros foram excluidos logicamente." << endl;
        cout << endl << "----------------------------" << endl << endl;
    }
    
    file.flush();
    system("pause");
}

void pesquisa(fstream &file, string nomearquivo){
    Utilitaria::limparTela();

    cout << endl << "============================" << endl;
    cout << endl << "PESQUISA PRODUTO" << endl ;
    cout << endl << "============================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    bool encontrou = false;
    produto pesquisa;
    int idpesquisa;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    file.seekg(0, ios::beg);

    cout << "Qual o id do produto pesquisado: ";
    cin >> idpesquisa;
    cout << endl;

    cout << endl << "----------------------------" << endl << endl;

    while (file.read(reinterpret_cast<char*>(&pesquisa), sizeof(produto))) {

        if(pesquisa.id == idpesquisa){
            encontrou = true;

            cout << "ID: " << pesquisa.id;
            cout << endl << "Nome: " << pesquisa.nome;
            cout << endl << "Preco: " << fixed << setprecision(2) << pesquisa.preco;
            cout << endl << "Valido: " << (pesquisa.valido ? "Sim" : "Nao (Excluido)");

            cout << endl << endl << "----------------------------" << endl << endl;
            break;
        }

    }

    if (encontrou == false) {
        cout << "Produto nao encontrado." << endl;
    }

    cout << "============================" << endl << endl;
    system("pause");
}

void automatizarConsulta(fstream &file, string nomearquivo){
    Utilitaria::limparTela();
    produto consulta;
    int validosEncontrados = 0, invalidosEncontrados = 0;
    int qtdeValidos = 0, qtdeInvalidos = 0;

    cout << endl << "============================" << endl;
    cout << endl << "MOSTRAR QUANTIDADE DE PRODUTOS" << endl ;
    cout << endl << "============================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    cout << "Qual a quantidade de produtos VALIDOS a serem mostrados: ";
    cin >> qtdeValidos;
    cout << endl;

    cout << "Qual a quantidade de produtos INVALIDOS a serem mostrados: ";
    cin >> qtdeInvalidos;
    cout << endl;

    cout << endl << "----------------------------" << endl << endl;

    while (file.read(reinterpret_cast<char*>(&consulta), sizeof(produto)) && (validosEncontrados < qtdeValidos || invalidosEncontrados < qtdeInvalidos)) {
        
        if (consulta.valido && validosEncontrados < qtdeValidos) {
            cout << "ID: " << consulta.id;
            cout << endl << "Nome: " << consulta.nome;
            cout << endl << "Preco: " << fixed << setprecision(2) << consulta.preco;
            cout << endl << "Valido: " << (consulta.valido ? "Sim" : "Nao (Excluido)");

            cout << endl << endl << "----------------------------" << endl << endl;
            validosEncontrados++;
        } 
        else if (!consulta.valido && invalidosEncontrados < qtdeInvalidos) {
            cout << "ID: " << consulta.id;
            cout << endl << "Nome: " << consulta.nome;
            cout << endl << "Preco: " << fixed << setprecision(2) << consulta.preco;
            cout << endl << "Valido: " << (consulta.valido ? "Sim" : "Nao (Excluido)");

            cout << endl << endl << "----------------------------" << endl << endl;
            invalidosEncontrados++;
        }
    }

    cout << endl << "Busca finalizada!" << endl;
    cout << endl << "Numero de VALIDOS encontrados: " << validosEncontrados << endl;
    cout << endl << "Numero de INVALIDOS encontrados: " << invalidosEncontrados << endl << endl;

    cout << endl << endl << "----------------------------" << endl << endl;

    system("pause");
}

void mostrartudo(fstream &file, string nomearquivo){
    Utilitaria::limparTela();

    produto pesquisa;
    bool vazio = true;

    cout << endl << "============================" << endl;
    cout << endl << "LISTAGEM DE TODOS OS PRODUTOS" << endl ;
    cout << endl << "============================" << endl << endl;

    file.clear();
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "O arquivo selecionado esta totalmente vazio." << endl;
        cout << endl << "----------------------------" << endl << endl;
        system("pause");
        return;
    }
    file.clear();
    file.seekg(0, ios::beg);

    while (file.read(reinterpret_cast<char*>(&pesquisa), sizeof(produto))) {
        vazio = false;
    
        cout << "ID: " << pesquisa.id;
        cout << endl << "Nome: " << pesquisa.nome;
        cout << endl << "Preco: " << fixed << setprecision(2) << pesquisa.preco;
        cout << endl << "Valido: " << (pesquisa.valido ? "Sim" : "Nao (Excluido)");

        cout << endl << endl << "----------------------------" << endl << endl;

    }

    if(vazio == true){
        cout << "Nenhum registro encontrado no arquivo." << endl;
    }

    cout << "============================" << endl << endl;
    system("pause");
}

int descobrirProximoId(fstream &file){
    produto p;
    int maiorId = 0;

    file.clear();
    file.seekg(0, ios::beg);

    while(file.read(reinterpret_cast<char*>(&p), sizeof(produto))) {
        if(p.id > maiorId) maiorId = p.id;
    }

    return maiorId + 1;
}

void menuprincipal(){
    cout << endl << endl;

    cout << "============================" << endl;
    cout << endl << "MENU PRINCIPAL" << endl ;
    cout << endl << "============================" << endl << endl;

    cout << "[1] - cadastrar" << endl;
    cout << "[2] - consultar" << endl;
    cout << "[3] - excluir" << endl;
    cout << "[4] - atualizar" << endl;
    cout << "[5] - limpar" << endl;
    cout << "[6] - fechar" << endl;

    cout << endl << "----------------------------" << endl;

    cout << endl;
}

void menucadastrar(fstream &file, string nomearquivo){
    int opcao;
    bool voltar = false;

    while (voltar == false){
        Utilitaria::limparTela();
        cout << endl << endl;

        cout << "============================" << endl;
        cout << endl <<"MENU CADASTRAR" << endl ;
        cout << endl << "============================" << endl << endl;

        cout << "[1] - cadastrar" << endl;
        cout << "[2] - cadastrar automaticamente" << endl;
        cout << "[3] - voltar" << endl;
        cout << "[4] - fechar" << endl;

        cout << endl << "----------------------------" << endl << endl;

        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << endl;

        switch(opcao){
            case 1:
                cadastrar(file, nomearquivo);
                break;
            case 2:
                automatizarCadastros(file, nomearquivo);
                break;
            case 3:
                voltar = true;
                break;
            case 4:
                file.close();
                exit(0);
                break;
            default:
                cout << "Opcao invalida!" << endl;
                system("pause");
        }
    }
}

void menuconsultar(fstream &file, string nomearquivo){
    int opcao;
    bool voltar = false;

    while(voltar == false){
        Utilitaria::limparTela();
        cout << endl << endl;

        cout << "============================" << endl;
        cout << endl << "MENU CONSULTAR" << endl ;
        cout << endl << "============================" << endl << endl;

        cout << "[1] - pesquisar" << endl;
        cout << "[2] - mostrar tudo" << endl;
        cout << "[3] - pesquisa automatica" << endl;
        cout << "[4] - voltar" << endl;
        cout << "[5] - fechar" << endl;

        cout << endl << "----------------------------" << endl << endl;

        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << endl;

        switch(opcao){
            case 1:
                menuconsultaespecifica(file, nomearquivo);
                break;
            case 2:
                mostrartudo(file, nomearquivo);
                break;
            case 3:
                automatizarConsulta(file, nomearquivo);
                break;
            case 4:
                voltar = true;
                break;
            case 5:
                file.close();
                exit(0);
                break;
            default:
                cout << "Opcao invalida!" << endl;
                system("pause");
        }
    }
}

void menuconsultaespecifica(fstream &file, string nomearquivo){
    int opcao;
    bool voltar = false;

    while(voltar == false){
        Utilitaria::limparTela();
        cout << endl << endl;

        cout << "============================" << endl;
        cout << endl << "MENU CONSULTA ESPECIFICA" << endl ;
        cout << endl << "============================" << endl << endl;

        cout << "[1] - consultar" << endl;
        cout << "[2] - voltar" << endl;
        cout << "[3] - fechar" << endl;

        cout << endl << "----------------------------" << endl << endl;

        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << endl;

        switch(opcao){
            case 1:
                pesquisa(file, nomearquivo);
                break;
            case 2:
                voltar = true;
                break;
            case 3:
                file.close();
                exit(0);
                break;
            default:
                cout << "Opcao invalida!" << endl;
                system("pause");
        }
    }
}

void menuexclusao(fstream &file, string nomearquivo){
    int opcao;
    bool voltar = false;

    while(voltar == false){
        Utilitaria::limparTela();
        cout << endl << endl;

        cout << "============================" << endl;
        cout << endl << "MENU EXCLUIR" << endl ;
        cout << endl << "============================" << endl << endl;

        cout << "[1] - excluir" << endl;
        cout << "[2] - excluir automatico" << endl;
        cout << "[3] - voltar" << endl;
        cout << "[4] - fechar" << endl;

        cout << endl << "----------------------------" << endl << endl;

        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << endl;

        switch(opcao){
            case 1:
                excluir(file, nomearquivo);
                break;
            case 2:
                automatizarExclusao(file, nomearquivo);
                break;
            case 3:
                voltar = true;
                break;
            case 4:
                file.close();
                exit(0);
                break;
            default:
                cout << "Opcao invalida!" << endl;
                system("pause");
        }
    }
}

void menuatualizacao(fstream &file, string nomearquivo){
    int opcao;
    bool voltar = false;

    while(voltar == false){
        Utilitaria::limparTela();
        cout << endl << endl;

        cout << "============================" << endl;
        cout << endl << "MENU ATUALIZAR" << endl ;
        cout << endl << "============================" << endl << endl;

        cout << "[1] - atualizar" << endl;
        cout << "[2] - voltar" << endl;
        cout << "[3] - fechar" << endl;

        cout << endl << "----------------------------" << endl << endl;

        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << endl;

        switch(opcao){
            case 1:
                atualizar(file, nomearquivo);
                break;
            case 2:
                voltar = true;
                break;
            case 3:
                file.close();
                exit(0);
                break;
            default:
                cout << "Opcao invalida!" << endl;
                system("pause");
        }
    }
}

void menulimpar(fstream &file, string nomearquivo){
    int opcao;
    bool voltar = false;

    while(voltar == false){
        Utilitaria::limparTela();
        cout << endl << endl;

        cout << "============================" << endl;
        cout << endl << "MENU LIMPAR" << endl ;
        cout << endl << "============================" << endl << endl;

        cout << "[1] - limpar invalidos" << endl;
        cout << "[2] - excluir todos os dados" << endl;
        cout << "[3] - voltar" << endl;
        cout << "[4] - fechar" << endl;

        cout << endl << "----------------------------" << endl << endl;

        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cout << endl;

        switch(opcao){
            case 1:
                limpar(file, nomearquivo);
                break;
            case 2:
                esvaziar(file, nomearquivo);
                break;
            case 3:
                voltar = true;
                break;
            case 4:
                file.close();
                exit(0);
                break;
            default:
                cout << "Opcao invalida!" << endl;
                system("pause");
        }
    }
}