#include <algorithm>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <vector>

struct Tutor {
    int id;
    std::string nome;
    std::string telefone;
};

struct Animal {
    int id;
    std::string nome;
    std::string especie;
    std::string raca;
    int idade;
    int tutorId;
};

struct Veterinario {
    int id;
    std::string nome;
    std::string especialidade;
};

struct Procedimento {
    std::string descricao;
};

struct Consulta {
    int id;
    std::string data;
    int veterinarioId;
    int animalId;
    std::string descricaoAtendimento;
    std::vector<Procedimento> procedimentos;
};

class ClinicRepository {
public:
    int nextTutorId = 1;
    int nextAnimalId = 1;
    int nextVeterinarioId = 1;
    int nextConsultaId = 1;

    std::vector<Tutor> tutores;
    std::vector<Animal> animais;
    std::vector<Veterinario> veterinarios;
    std::vector<Consulta> consultas;

    Tutor adicionarTutor(const std::string& nome, const std::string& telefone) {
        Tutor t{nextTutorId++, nome, telefone};
        tutores.push_back(t);
        return t;
    }

    Animal adicionarAnimal(const std::string& nome, const std::string& especie,
                           const std::string& raca, int idade, int tutorId) {
        Animal a{nextAnimalId++, nome, especie, raca, idade, tutorId};
        animais.push_back(a);
        return a;
    }

    Veterinario adicionarVeterinario(const std::string& nome, const std::string& especialidade) {
        Veterinario v{nextVeterinarioId++, nome, especialidade};
        veterinarios.push_back(v);
        return v;
    }

    Consulta adicionarConsulta(const std::string& data, int veterinarioId, int animalId,
                               const std::string& descricaoAtendimento,
                               const std::vector<Procedimento>& procedimentos) {
        Consulta c{nextConsultaId++, data, veterinarioId, animalId, descricaoAtendimento, procedimentos};
        consultas.push_back(c);
        return c;
    }

    bool removerConsulta(int consultaId) {
        auto it = std::remove_if(consultas.begin(), consultas.end(),
                                 [consultaId](const Consulta& c) { return c.id == consultaId; });
        if (it == consultas.end()) return false;
        consultas.erase(it, consultas.end());
        return true;
    }

    std::optional<Tutor> buscarTutor(int id) const {
        for (const auto& t : tutores) if (t.id == id) return t;
        return std::nullopt;
    }

    std::optional<Animal> buscarAnimal(int id) const {
        for (const auto& a : animais) if (a.id == id) return a;
        return std::nullopt;
    }

    std::optional<Veterinario> buscarVeterinario(int id) const {
        for (const auto& v : veterinarios) if (v.id == id) return v;
        return std::nullopt;
    }
};

class ClinicService {
public:
    ClinicService(ClinicRepository& repository) : repo(repository) {}

    Tutor cadastrarTutor(const std::string& nome, const std::string& telefone) {
        return repo.adicionarTutor(nome, telefone);
    }

    Animal cadastrarAnimal(const std::string& nome, const std::string& especie,
                           const std::string& raca, int idade, int tutorId) {
        if (!repo.buscarTutor(tutorId)) {
            throw std::runtime_error("Tutor não encontrado.");
        }
        return repo.adicionarAnimal(nome, especie, raca, idade, tutorId);
    }

    Veterinario cadastrarVeterinario(const std::string& nome, const std::string& especialidade) {
        return repo.adicionarVeterinario(nome, especialidade);
    }

    Consulta agendarConsulta(const std::string& data, int veterinarioId, int animalId,
                             const std::string& descricaoAtendimento,
                             const std::vector<Procedimento>& procedimentos) {
        if (!repo.buscarVeterinario(veterinarioId)) {
            throw std::runtime_error("Veterinário não encontrado.");
        }
        if (!repo.buscarAnimal(animalId)) {
            throw std::runtime_error("Animal não encontrado.");
        }
        return repo.adicionarConsulta(data, veterinarioId, animalId, descricaoAtendimento, procedimentos);
    }

    bool cancelarConsulta(int consultaId) {
        return repo.removerConsulta(consultaId);
    }

    std::vector<Consulta> listarConsultasPorVeterinario(int veterinarioId) const {
        std::vector<Consulta> resultado;
        for (const auto& c : repo.consultas) {
            if (c.veterinarioId == veterinarioId) resultado.push_back(c);
        }
        return resultado;
    }

    std::vector<Consulta> historicoPorAnimal(int animalId) const {
        std::vector<Consulta> resultado;
        for (const auto& c : repo.consultas) {
            if (c.animalId == animalId) resultado.push_back(c);
        }
        return resultado;
    }

private:
    ClinicRepository& repo;
};

void mostrarMenu() {
    std::cout << "===== Clínica Veterinária =====\n";
    std::cout << "1. Cadastrar tutor\n";
    std::cout << "2. Cadastrar animal\n";
    std::cout << "3. Cadastrar veterinário\n";
    std::cout << "4. Agendar consulta\n";
    std::cout << "5. Cancelar consulta\n";
    std::cout << "6. Listar consultas por veterinário\n";
    std::cout << "7. Histórico por animal\n";
    std::cout << "0. Sair\n";
    std::cout << "Escolha: ";
}

int main() {
    ClinicRepository repo;
    ClinicService service(repo);

    while (true) {
        mostrarMenu();
        int opcao;
        std::cin >> opcao;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try {
            if (opcao == 0) {
                break;
            } else if (opcao == 1) {
                std::string nome, telefone;
                std::cout << "Nome do tutor: ";
                std::getline(std::cin, nome);
                std::cout << "Telefone: ";
                std::getline(std::cin, telefone);
                auto tutor = service.cadastrarTutor(nome, telefone);
                std::cout << "Tutor cadastrado com ID " << tutor.id << "\n";
            } else if (opcao == 2) {
                int tutorId, idade;
                std::string nome, especie, raca;
                std::cout << "Nome do animal: ";
                std::getline(std::cin, nome);
                std::cout << "Espécie: ";
                std::getline(std::cin, especie);
                std::cout << "Raça: ";
                std::getline(std::cin, raca);
                std::cout << "Idade: ";
                std::cin >> idade;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "ID do tutor: ";
                std::cin >> tutorId;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                auto animal = service.cadastrarAnimal(nome, especie, raca, idade, tutorId);
                std::cout << "Animal cadastrado com ID " << animal.id << "\n";
            } else if (opcao == 3) {
                std::string nome, especialidade;
                std::cout << "Nome do veterinário: ";
                std::getline(std::cin, nome);
                std::cout << "Especialidade: ";
                std::getline(std::cin, especialidade);
                auto vet = service.cadastrarVeterinario(nome, especialidade);
                std::cout << "Veterinário cadastrado com ID " << vet.id << "\n";
            } else if (opcao == 4) {
                int vetId, animalId;
                std::string data, descricao;
                std::cout << "Data da consulta: ";
                std::getline(std::cin, data);
                std::cout << "ID do veterinário: ";
                std::cin >> vetId;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "ID do animal: ";
                std::cin >> animalId;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Descrição do atendimento: ";
                std::getline(std::cin, descricao);

                std::vector<Procedimento> procedimentos;
                std::cout << "Quantos procedimentos? ";
                int quantidade;
                std::cin >> quantidade;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                for (int i = 0; i < quantidade; ++i) {
                    Procedimento p;
                    std::cout << "Descrição do procedimento " << (i + 1) << ": ";
                    std::getline(std::cin, p.descricao);
                    procedimentos.push_back(p);
                }

                auto consulta = service.agendarConsulta(data, vetId, animalId, descricao, procedimentos);
                std::cout << "Consulta agendada com ID " << consulta.id << "\n";
            } else if (opcao == 5) {
                int consultaId;
                std::cout << "ID da consulta a cancelar: ";
                std::cin >> consultaId;
                if (service.cancelarConsulta(consultaId)) {
                    std::cout << "Consulta cancelada.\n";
                } else {
                    std::cout << "Consulta não encontrada.\n";
                }
            } else if (opcao == 6) {
                int vetId;
                std::cout << "ID do veterinário: ";
                std::cin >> vetId;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                auto consultas = service.listarConsultasPorVeterinario(vetId);
                if (consultas.empty()) {
                    std::cout << "Nenhuma consulta encontrada.\n";
                } else {
                    for (const auto& c : consultas) {
                        std::cout << "Consulta ID " << c.id << " | Data: " << c.data
                                  << " | Animal ID: " << c.animalId << "\n";
                    }
                }
            } else if (opcao == 7) {
                int animalId;
                std::cout << "ID do animal: ";
                std::cin >> animalId;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                auto historico = service.historicoPorAnimal(animalId);
                if (historico.empty()) {
                    std::cout << "Nenhum atendimento encontrado.\n";
                } else {
                    for (const auto& c : historico) {
                        std::cout << "Consulta ID " << c.id << " | Data: " << c.data
                                  << " | Veterinário ID: " << c.veterinarioId << "\n";
                    }
                }
            } else {
                std::cout << "Opção inválida.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Erro: " << ex.what() << "\n";
        }

        std::cout << "\n";
    }

    std::cout << "Encerrando sistema.\n";
    return 0;
}
