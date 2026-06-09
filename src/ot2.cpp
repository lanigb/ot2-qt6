
#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <otapplication.h>




int main(int argc, char *argv[])
{
    OTApplication app(argc, argv);
    return app.exec();
}
