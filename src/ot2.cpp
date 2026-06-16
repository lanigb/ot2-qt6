#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <otapplication.h>
#include "otimageprovider.h"
#include <QtWebEngineCore/QWebEngineUrlScheme>

// Le scheme doit etre enregistre avant QCoreApplication
// Q_COREAPP_STARTUP_FUNCTION garantit cet ordre
Q_COREAPP_STARTUP_FUNCTION(OTRegisterImageScheme)

int main(int argc, char *argv[])
{
    OTApplication app(argc, argv);
    return app.exec();
}
