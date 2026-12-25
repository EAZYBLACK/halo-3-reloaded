#ifndef SIMULATION_SIMULATION_WATCHER_H
#define SIMULATION_SIMULATION_WATCHER_H

class c_simulation_watcher;
enum e_network_session_boot_reason;

extern "C" void simulation_watcher_boot_machines(c_simulation_watcher *watcher, unsigned long boot_machine_mask, e_network_session_boot_reason boot_reason);

#endif // SIMULATION_SIMULATION_WATCHER_H
