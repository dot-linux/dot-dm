#pragma once

#include <string>

namespace dm {

// A VT in KD_GRAPHICS that comes to the front keeps the previous master's
// frame instead of showing the console.
bool setGraphicsMode(int vt);

// Undoes setGraphicsMode when nobody took the VT: in front, KD_GRAPHICS with
// VT_AUTO makes the kernel ignore every VT switch (change_console).
void restoreTextMode(int vt);

// logind has taken the VT for a session's controller (VT_PROCESS).
bool isControlled(int vt);

int activeVt();

// logind's ActivateSession: the VT switch plus the DRM and input handover.
bool activateSession(const std::string &sessionId);

// activateSession from a VT that still shows a frame in KD_GRAPHICS (the boot
// splash, retained), without first putting it back into text mode: the console
// would paint the screen black, and the session's compositor carries over
// whatever is on screen. The VT is taken for the switch (VT_PROCESS) and given
// back to the kernel in text mode once another VT is in front.
bool activateSessionKeepingFrame(int fromVt, const std::string &sessionId);

} // namespace dm
