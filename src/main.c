#include <unistd.h>
#include "file_writer.h"
#include "dbus_helper.h"

int main(void) {
    init_file();

    while (1) {
        get_status_and_update_file();
        sleep(1);
    }

    return 0;
}
