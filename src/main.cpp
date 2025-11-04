#include "config.h"
#include "controller/app.h"

int main() {

	App* app = new App(1080,720);

	app->run();

	delete app;
	return 0;
}