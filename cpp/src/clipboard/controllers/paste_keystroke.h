#pragma once
#include "clipboard/controllers/foreground_tracker.h"
#include <QString>
#include <functional>

// Gives focus back to the target window, then presses Ctrl+V. Simulated keys have no
// recipient: they land wherever focus is at that moment, so activation comes first,
// retried on a timer because SetForegroundWindow returning does not mean it happened.
// On macOS the key is Command+V, sent once Command, Control, Option and Shift are all up, and it takes
// the accessibility permission; without it the content stays on the clipboard.
namespace jietuba::clipboard {
// Brings hwnd to the foreground, attaching to its input queue for the call.
bool set_foreground_window(Hwnd hwnd);
// Releases modifiers the user still holds from the hotkey that opened the window.
void release_modifiers();
// Presses Ctrl+V with a short gap between the key events; returns before they are all sent.
void send_ctrl_v();
// Waits for the window just brought to the front to settle, then releases modifiers and presses Ctrl+V.
void press_paste_keys();
// Ends an input method composition in progress in hwnd's thread, as losing the focus would, and keeps the
// input method's mode. Ctrl+V typed into a composition goes to the input method, not to the program.
void end_composition(Hwnd hwnd);
// Activates hwnd and pastes; with no target (closed window) pastes into the current
// foreground unless that is this application. kept_focus: hwnd kept the focus while the
// paste was chosen, so a composition there is ended first.
void paste_to_target(Hwnd hwnd, bool kept_focus = false);
#ifdef Q_OS_WIN
// The child control that owns the focus inside hwnd, or 0 when focus is on hwnd
// itself. Explorer's address bar is a child control: activating the top-level
// window puts focus on the file list, so simulated Ctrl+V has to be directed
// back to the control the user was typing in.
Hwnd focused_child_control(Hwnd hwnd);
// A visible Edit inside an Explorer window. The address bar only owns an Edit
// while it is in edit mode; losing activation hides it and clears the thread's
// focus, so neither remembered focus nor simulated keys can reach it.
Hwnd visible_address_bar_edit(Hwnd hwnd);
bool is_explorer_window(Hwnd hwnd);
#endif
// Hands every paste_to_target call to handler instead of pressing keys; empty restores.
void set_paste_to_target_for_test(std::function<void(Hwnd, bool)> handler);
// Hands every key event (virtual key, key up) to sender instead of the system; empty restores.
void set_key_sender_for_test(std::function<void(unsigned char, bool)> sender);
}
