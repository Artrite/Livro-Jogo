#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include <thread>
#include <chrono>
using namespace std;

void pausaAcao(int segundos) {
    cout << "\nEXECUTANDO A AÇÃO...\n";
    for (int i = segundos; i > 0; i--) {
        cout << i << "..." << flush;
        this_thread::sleep_for(chrono::seconds(1));
    }
    cout << "\n";
}

struct Opcao {
    string texto;
    float tempoExtra;
    string feedback;
};

struct Etapa {
    string titulo;
    string descricao;
    vector<Opcao> opcoes; // opcoes[0] sempre é a correta
};

float jogarEtapa(const Etapa& etapa, mt19937& rng) {
    cout << etapa.titulo << ":\n";
    cout << etapa.descricao << "\n";

    vector<int> indices = {0, 1, 2, 3};
    shuffle(indices.begin(), indices.end(), rng);

    for (int i = 0; i < 4; i++) {
        cout << (i + 1) << ") " << etapa.opcoes[indices[i]].texto << "\n";
    }

    int escolha;
    while (!(cin >> escolha) || escolha < 1 || escolha > 4) {
        cout << "Escolha inválida. Digite um número entre 1 e 4: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    // 1) pausa simulando a ação
    pausaAcao(3);

    // 2) exibe tempo perdido da escolha
    const Opcao& opcaoEscolhida = etapa.opcoes[indices[escolha - 1]];
    cout << "Tempo perdido nesta etapa: " << opcaoEscolhida.tempoExtra << "s\n";

    // 3) feedback da jogada
    cout << opcaoEscolhida.feedback << "\n";

    return opcaoEscolhida.tempoExtra;
}

int main() {
    mt19937 rng(static_cast<unsigned>(time(nullptr)));

    cout << "=== CORRIDA FINAL ===\n";
    cout << "Última volta. O som dos motores ecoa como um trovão constante.\n";
    cout << "Você está colado no líder. Cada curva agora é uma decisão de vida ou derrota.\n\n";

    vector<Etapa> etapas = {
        {
            "ETAPA 1",
            "Depois de uma reta longa, você e seu adversário passam dos 250 km/h.\n"
            "À frente, uma curva fechada surge rapidamente. Não há tempo para dúvidas.\n",
            {
                {"Frear forte antes e manter linha interna",  0.0f, "Perfeito. Você encaixa o carro com precisão cirúrgica."},
                {"Frear levemente e manter velocidade",       0.3f, "Boa leitura, mas abriu levemente na saída."},
                {"Frear tarde tentando ganhar tempo",         0.8f, "Freou tarde demais. O carro escapa um pouco."},
                {"Manter velocidade e corrigir depois",       1.2f, "Arriscado demais. Você luta para manter controle."},
            }
        },
        {
            "ETAPA 2",
            "Saindo da curva, uma longa reta se abre. O adversário está metros à frente.\n"
            "O botão de nitro está pronto. A decisão aqui pode mudar tudo.\n",
            {
                {"Usar nitro parcialmente",     0.0f, "Uso inteligente. Você reduz a distância com controle."},
                {"Guardar nitro para o final",  0.5f, "Boa estratégia, mas perdeu tempo agora."},
                {"Usar nitro imediatamente",    0.9f, "Gastou cedo demais. Faltou planejamento."},
                {"Manter aceleração constante", 1.3f, "Faltou agressividade na reta."},
            }
        },
        {
            "ETAPA 3",
            "A pista se transforma em curvas em S. O carro precisa dançar\n"
            "de um lado para o outro com precisão milimétrica.\n",
            {
                {"Fazer curvas suaves mantendo ritmo",        0.0f, "Execução perfeita. Você flui pela pista."},
                {"Reduzir velocidade para garantir controle", 0.6f, "Seguro demais. Perdeu ritmo."},
                {"Entrar forte na primeira curva",            1.0f, "Entrou forte demais e perdeu fluidez."},
                {"Acelerar para sair mais rápido",            1.6f, "Descontrolou o carro nas transições."},
            }
        },
        {
            "ETAPA 4",
            "Você está lado a lado com o adversário. Dá para ver cada movimento dele.\n"
            "A ultrapassagem está ali... mas qualquer erro pode acabar com tudo.\n",
            {
                {"Ultrapassar por dentro",    0.0f, "Ultrapassagem perfeita! Você abre vantagem."},
                {"Pressionar esperando erro", 0.7f, "Boa leitura, mas demorou para agir."},
                {"Esperar reta seguinte",     1.2f, "Seguro demais. Perdeu a chance."},
                {"Ultrapassar por fora",      1.8f, "Trajetória longa demais."},
            }
        },
        {
            "ETAPA 5",
            "Uma curva rápida aparece, exigindo coragem e precisão.\n"
            "O carro vibra enquanto você decide até onde pode forçar.\n",
            {
                {"Manter linha ideal com leve aceleração", 0.0f, "Perfeito. Controle e velocidade equilibrados."},
                {"Acelerar mais que o necessário",         0.6f, "Quase perdeu controle na saída."},
                {"Frear levemente por segurança",          1.0f, "Perdeu velocidade importante."},
                {"Virar agressivamente",                   1.5f, "Perdeu estabilidade na curva."},
            }
        },
        {
            "ETAPA 6",
            "A pista entra em um trecho estreito cercado por barreiras.\n"
            "Não há espaço para erro. Qualquer movimento errado pode custar caro.\n",
            {
                {"Manter linha central com controle total", 0.0f, "Execução limpa e precisa."},
                {"Aproximar demais das laterais",          0.5f, "Quase tocou na barreira."},
                {"Reduzir velocidade demais",              1.0f, "Perdeu tempo precioso."},
                {"Arriscar ultrapassagem",                 1.7f, "Movimento perigoso demais."},
            }
        },
        {
            "ETAPA 7",
            "Uma descida acentuada aumenta ainda mais a velocidade.\n"
            "O carro parece mais leve, quase instável.\n",
            {
                {"Controlar aceleração e estabilidade", 0.0f, "Controle absoluto mesmo em alta velocidade."},
                {"Acelerar ao máximo",                  0.7f, "Rápido, mas difícil de controlar."},
                {"Frear levemente",                     1.1f, "Perdeu embalo na descida."},
                {"Ignorar o controle",                  1.8f, "Quase perdeu o carro."},
            }
        },
        {
            "ETAPA 8",
            "Uma curva cega surge. Você não consegue ver a saída.\n"
            "Tudo depende da sua leitura da pista.\n",
            {
                {"Confiar na linha ideal",        0.0f, "Leitura perfeita da pista."},
                {"Frear mais que o necessário",   0.6f, "Seguro, mas lento."},
                {"Entrar agressivo",              1.2f, "Arriscou demais."},
                {"Hesitar na entrada",            1.9f, "Perdeu totalmente o timing."},
            }
        },
        {
            "ETAPA 9",
            "A reta final se aproxima, mas ainda há uma sequência técnica.\n"
            "Seu adversário ainda está na disputa.\n",
            {
                {"Manter ritmo constante",       0.0f, "Consistência perfeita."},
                {"Acelerar demais",              0.6f, "Quase perdeu controle."},
                {"Reduzir para garantir",        1.1f, "Perdeu tempo importante."},
                {"Tentar manobra arriscada",     1.8f, "Movimento desnecessário."},
            }
        },
        {
            "ETAPA 10",
            "Última curva. O público está de pé.\n"
            "Tudo desacelera por um instante... e depois explode em velocidade.\n"
            "A saída dessa curva decide tudo.\n",
            {
                {"Manter controle e acelerar gradual", 0.0f, "Controle absoluto. Execução impecável."},
                {"Acelerar forte na saída",            0.5f, "Quase perfeito."},
                {"Frear mais para garantir tração",    1.2f, "Seguro demais."},
                {"Tentar sair muito rápido",           2.0f, "Perdeu tração no momento decisivo."},
            }
        }
    };

    float tempoPerdido = 0.0f;

    for (int i = 0; i < (int)etapas.size(); i++) {
        tempoPerdido += jogarEtapa(etapas[i], rng);
        cout << "Tempo total acumulado: " << tempoPerdido << "s\n\n";
    }

    cout << "=== RESULTADO FINAL ===\n";
    cout << "Tempo total perdido: " << tempoPerdido << "s\n";

    // Faixas ajustadas: 10 etapas, mínimo 0s (tudo certo), máximo ~15s (tudo errado)
    if      (tempoPerdido == 0.0f) cout << "LENDÁRIO! Execução perfeita em todas as etapas. Você é um piloto nato.\n";
    else if (tempoPerdido < 3.0f)  cout << "PILOTO PRO! Vitória consistente com poucos erros.\n";
    else if (tempoPerdido < 7.0f)  cout << "Mesmo com alguns erros, você cruzou primeiro. Boa corrida!\n";
    else                           cout << "Derrota... seu rival foi mais preciso quando importava.\n";

    return 0;
}