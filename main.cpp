#include "core/ChatSystem.h"
#include "ui/CLI.h"

int main() {

    ChatSystem system;
    CLI ui(system);

    ui.start();

    return 0;
}