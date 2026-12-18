#include "crow.h"
#include "api/Routes.h"
#include "db/Schema.h"

int main()
{
    if (!db::aplicarSchema())   // Auxilia para não inicializar manualmente a database
        return 1;
    
        crow::SimpleApp app;

    api::registrarRotas(app);

    app.port(5000).multithreaded().run();

    return 0;
}
