#include "crow.h"
#include "api/Routes.h"

int main()
{
    crow::SimpleApp app;

    api::registrarRotas(app);

    app.port(8080).multithreaded().run();

    return 0;
}
