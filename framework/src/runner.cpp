#include <VisaahFramework/runner.h>

Runner::Runner() {
    renderer = new Renderer();
}

Runner::~Runner() {
    delete renderer;
}

void Runner::run() {
    renderer->initialize();

    while(renderer->isRunning()) {
        renderer->update();
    }

    renderer->cleanup();
}
