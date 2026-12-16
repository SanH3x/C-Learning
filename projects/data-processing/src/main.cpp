#include "api/Routes.h"
#include "crow.h"

int main() {
    crow::SimpleApp app;

    api::registrarRotas(app);

    app.port(5000).multithreaded().run();

    return 0;
}
