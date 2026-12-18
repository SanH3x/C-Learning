#pragma once
#include "crow.h"
#include "../repositories/DatasetRepository.h"
#include "../repositories/JobRepository.h"
#include "../repositories/StatisticsRepository.h"
#include "../services/JobManager.h"
#include "../services/CsvParser.h"
#include "../services/StatisticsEngine.h"

namespace api {

inline crow::json::wvalue datasetParaJson(const Dataset& d)
{
    crow::json::wvalue j;
    j["id"] = d.id;
    j["nome"] = d.nome;
    j["nome_arquivo_original"] = d.nomeArquivoOriginal;
    j["quantidade_linhas"] = d.quantidadeLinhas;
    j["quantidade_colunas"] = d.quantidadeColunas;
    j["criado_em"] = d.criadoEm;
    j["colunas"] = d.colunas;
    return j;
}

inline crow::json::wvalue jobParaJson(const Job& j)
{
    crow::json::wvalue json;
    json["id"] = j.id;
    json["dataset_id"] = j.datasetId;
    json["status"] = jobStatusParaTexto(j.status);
    json["criado_em"] = j.criadoEm;

    if (j.mensagemErro) json["mensagem_erro"] = *j.mensagemErro;
    if (j.finalizadoEm) json["finalizado_em"] = *j.finalizadoEm;

    return json;
}

inline crow::json::wvalue estatisticaParaJson(const EstatisticaColuna& e)
{
    crow::json::wvalue j;
    j["coluna"] = e.coluna;
    j["quantidade"] = e.quantidade;
    j["media"] = e.media;
    j["mediana"] = e.mediana;
    j["desvio_padrao"] = e.desvioPadrao;
    j["minimo"] = e.minimo;
    j["maximo"] = e.maximo;
    j["q1"] = e.q1;
    j["q3"] = e.q3;
    return j;
}

inline void registrarRotas(crow::SimpleApp& app)
{
    static repo::DatasetRepository datasetRepo;
    static repo::JobRepository jobRepo;
    static repo::StatisticsRepository statsRepo;
    static servicos::JobManager jobManager;

    // ---------------------------------------------------------------
    // POST /api/datasets -- envia um conjunto de dados (CSV no corpo)
    // Exemplo: curl -X POST "localhost:8080/api/datasets?nome=vendas" --data-binary @dados.csv
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/datasets").methods(crow::HTTPMethod::POST)
    ([&](const crow::request& req) {
        auto nomeParam = req.url_params.get("nome");
        std::string nomeDataset = nomeParam ? nomeParam : "dataset_sem_nome";

        auto parseado = csv::parsear(req.body);
        if (!parseado)
        {
            crow::json::wvalue erro;
            erro["erro"] = parseado.error();
            return crow::response(422, erro); // 422: entidade nao processavel
        }

        int id = datasetRepo.salvar(nomeDataset, nomeDataset + ".csv", *parseado, req.body);
        auto dataset = datasetRepo.buscarPorId(id);

        return crow::response(201, datasetParaJson(*dataset));
    });

    // ---------------------------------------------------------------
    // GET /api/datasets -- lista todos os conjuntos de dados enviados
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/datasets").methods(crow::HTTPMethod::GET)
    ([&]() {
        auto lista = datasetRepo.listar();

        std::vector<crow::json::wvalue> itens;
        for (const auto& d : lista)
            itens.push_back(datasetParaJson(d));

        crow::json::wvalue resposta;
        resposta["datasets"] = std::move(itens);
        return resposta;
    });

    // ---------------------------------------------------------------
    // POST /api/datasets/{id}/process -- dispara o processamento
    // Responde 202 (Accepted) na hora; o trabalho roda em background.
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/datasets/<int>/process").methods(crow::HTTPMethod::POST)
    ([&](int datasetId) {
        auto resultado = jobManager.iniciar(datasetId);

        if (!resultado)
        {
            crow::json::wvalue erro;
            erro["erro"] = resultado.error();
            return crow::response(404, erro);
        }

        crow::json::wvalue resposta;
        resposta["job_id"] = *resultado;
        resposta["status"] = "pending";
        resposta["mensagem"] = "Processamento iniciado. Consulte GET /api/jobs/" +
                                std::to_string(*resultado);

        return crow::response(202, resposta);
    });

    // ---------------------------------------------------------------
    // GET /api/datasets/{id}/statistics -- consulta estatisticas
    // Filtro opcional: ?filter_column=idade&filter_op=gt&filter_value=18
    // Com filtro, as estatisticas sao recalculadas na hora sobre os
    // dados filtrados, em vez de usar o resultado pre-calculado do job.
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/datasets/<int>/statistics").methods(crow::HTTPMethod::GET)
    ([&](const crow::request& req, int datasetId) {
        auto colunaFiltro = req.url_params.get("filter_column");
        auto operadorFiltro = req.url_params.get("filter_op");
        auto valorFiltroTexto = req.url_params.get("filter_value");

        bool temFiltro = colunaFiltro && operadorFiltro && valorFiltroTexto;

        if (temFiltro)
        {
            auto dadosBrutos = datasetRepo.buscarDadosBrutos(datasetId);
            if (!dadosBrutos)
            {
                crow::json::wvalue erro;
                erro["erro"] = "Dataset nao encontrado";
                return crow::response(404, erro);
            }

            auto parseado = csv::parsear(*dadosBrutos);
            if (!parseado)
            {
                crow::json::wvalue erro;
                erro["erro"] = parseado.error();
                return crow::response(422, erro);
            }

            double valorNumerico;
            try {
                valorNumerico = std::stod(valorFiltroTexto);
            } catch (...) {
                crow::json::wvalue erro;
                erro["erro"] = "filter_value precisa ser numerico";
                return crow::response(400, erro);
            }

            auto filtrado = stats::filtrar(*parseado, colunaFiltro, operadorFiltro, valorNumerico);
            if (!filtrado)
            {
                crow::json::wvalue erro;
                erro["erro"] = filtrado.error();
                return crow::response(400, erro);
            }

            auto estatisticas = stats::calcularTodasAsColunas(*filtrado);

            std::vector<crow::json::wvalue> itens;
            for (const auto& e : estatisticas)
                itens.push_back(estatisticaParaJson(e));

            crow::json::wvalue resposta;
            resposta["dataset_id"] = datasetId;
            resposta["filtro_aplicado"] = true;
            resposta["linhas_apos_filtro"] = static_cast<int>(filtrado->linhas.size());
            resposta["estatisticas"] = std::move(itens);

            return crow::response(200, resposta);
        }

        auto estatisticas = statsRepo.buscarMaisRecentePorDataset(datasetId);

        if (estatisticas.empty())
        {
            crow::json::wvalue erro;
            erro["erro"] = "Nenhum processamento concluido encontrado para este dataset. "
                            "Chame POST /api/datasets/" + std::to_string(datasetId) + "/process primeiro";
            return crow::response(404, erro);
        }

        std::vector<crow::json::wvalue> itens;
        for (const auto& e : estatisticas)
            itens.push_back(estatisticaParaJson(e));

        crow::json::wvalue resposta;
        resposta["dataset_id"] = datasetId;
        resposta["filtro_aplicado"] = false;
        resposta["estatisticas"] = std::move(itens);

        return crow::response(200, resposta);
    });

    // ---------------------------------------------------------------
    // GET /api/jobs/{id} -- consulta o status de um processamento
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/jobs/<int>").methods(crow::HTTPMethod::GET)
    ([&](int jobId) {
        auto job = jobRepo.buscarPorId(jobId);

        if (!job)
        {
            crow::json::wvalue erro;
            erro["erro"] = "Job nao encontrado";
            return crow::response(404, erro);
        }

        return crow::response(200, jobParaJson(*job));
    });

    // ---------------------------------------------------------------
    // GET /api/datasets/{id}/jobs -- extra: historico de processamentos
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/datasets/<int>/jobs").methods(crow::HTTPMethod::GET)
    ([&](int datasetId) {
        auto lista = jobRepo.listarPorDataset(datasetId);

        std::vector<crow::json::wvalue> itens;
        for (const auto& j : lista)
            itens.push_back(jobParaJson(j));

        crow::json::wvalue resposta;
        resposta["dataset_id"] = datasetId;
        resposta["jobs"] = std::move(itens);
        return resposta;
    });
    CROW_ROUTE(app, "/")
    ([](const crow::request&, crow::response& res) {
        res.set_static_file_info("index.html");
        res.end();
    });
    // ---------------------------------------------------------------
    // GET /api/datasets/{id}/rows -- linhas (produtos) do dataset
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/datasets/<int>/rows").methods(crow::HTTPMethod::GET)
    ([&](int datasetId) {
        auto brutos = datasetRepo.buscarDadosBrutos(datasetId);
        if (!brutos)
        {
            crow::json::wvalue erro;
            erro["erro"] = "Dataset nao encontrado";
            return crow::response(404, erro);
        }

        auto parseado = csv::parsear(*brutos);
        if (!parseado)
        {
            crow::json::wvalue erro;
            erro["erro"] = parseado.error();
            return crow::response(422, erro);
        }

        std::vector<crow::json::wvalue> linhas;
        for (const auto& l : parseado->linhas)
        {
            crow::json::wvalue item;
            item = l;
            linhas.push_back(std::move(item));
        }

        crow::json::wvalue resposta;
        resposta["colunas"] = parseado->cabecalho;
        resposta["linhas"] = std::move(linhas);
        return crow::response(200, resposta);
    });

    // ---------------------------------------------------------------
    // POST /api/datasets/{id}/rows -- adiciona um produto ao dataset
    // Corpo: {"produto":"Teclado","preco":"89.90","quantidade":"15"}
    // (valores como texto). O dataset precisa ter as colunas produto,
    // preco e quantidade; uma coluna "id", se existir, recebe o proximo numero.
    // Depois de adicionar, reprocesse o dataset para atualizar as estatisticas.
    // ---------------------------------------------------------------
    CROW_ROUTE(app, "/api/datasets/<int>/rows").methods(crow::HTTPMethod::POST)
    ([&](const crow::request& req, int datasetId) {
        auto erro = [](int codigo, const std::string& mensagem) {
            crow::json::wvalue e;
            e["erro"] = mensagem;
            return crow::response(codigo, e);
        };

        auto corpo = crow::json::load(req.body);
        if (!corpo)
            return erro(400, "JSON invalido no corpo da requisicao");

        for (const char* campo : {"produto", "preco", "quantidade"})
            if (!corpo.has(campo) || corpo[campo].t() != crow::json::type::String)
                return erro(400, std::string("Campo '") + campo + "' e obrigatorio e deve ser texto");

        std::string produto = corpo["produto"].s();
        std::string preco = corpo["preco"].s();
        std::string quantidade = corpo["quantidade"].s();
        produto = csv::aparar(produto);

        // O CSV e dividido por virgula, entao o nome nao pode ter virgula nem quebra de linha.
        if (produto.empty() || produto.find_first_of(",\r\n") != std::string::npos)
            return erro(400, "Nome do produto vazio ou com virgula/quebra de linha");

        auto numeroPreco = csv::paraNumero(csv::aparar(preco));
        auto numeroQuantidade = csv::paraNumero(csv::aparar(quantidade));
        if (!numeroPreco || *numeroPreco < 0)
            return erro(400, "preco precisa ser um numero maior ou igual a 0 (use ponto: 89.90)");
        if (!numeroQuantidade || *numeroQuantidade < 0)
            return erro(400, "quantidade precisa ser um numero maior ou igual a 0");

        auto brutos = datasetRepo.buscarDadosBrutos(datasetId);
        if (!brutos)
            return erro(404, "Dataset nao encontrado");

        auto parseado = csv::parsear(*brutos);
        if (!parseado)
            return erro(422, parseado.error());

        const auto& cabecalho = parseado->cabecalho;
        auto indice = [&](const std::string& nome) -> int {
            auto it = std::find(cabecalho.begin(), cabecalho.end(), nome);
            return it == cabecalho.end() ? -1 : static_cast<int>(it - cabecalho.begin());
        };

        for (const char* obrigatoria : {"produto", "preco", "quantidade"})
            if (indice(obrigatoria) < 0)
                return erro(422, std::string("O dataset nao tem a coluna '") + obrigatoria + "'");

        // Nova linha na ordem do cabecalho; colunas extras ficam vazias.
        std::vector<std::string> nova(cabecalho.size());
        nova[indice("produto")] = produto;
        nova[indice("preco")] = csv::aparar(preco);
        nova[indice("quantidade")] = csv::aparar(quantidade);

        int colunaId = indice("id");
        if (colunaId >= 0)
        {
            double maior = 0;
            for (const auto& l : parseado->linhas)
                if (auto n = csv::paraNumero(l[colunaId]))
                    maior = std::max(maior, *n);
            nova[colunaId] = std::to_string(static_cast<long long>(maior) + 1);
        }

        std::string linha;
        for (size_t i = 0; i < nova.size(); ++i)
        {
            if (i > 0) linha += ",";
            linha += nova[i];
        }

        std::string conteudo = *brutos;
        if (!conteudo.empty() && conteudo.back() != '\n') conteudo += '\n';
        conteudo += linha + "\n";

        int totalLinhas = static_cast<int>(parseado->linhas.size()) + 1;
        datasetRepo.atualizarDados(datasetId, conteudo, totalLinhas);

        crow::json::wvalue resposta;
        resposta["mensagem"] = "produto adicionado";
        resposta["quantidade_linhas"] = totalLinhas;
        return crow::response(201, resposta);
    });

    CROW_ROUTE(app, "/api/health")
    ([]() {
        return "ok\n";
    });
}

} // namespace api
