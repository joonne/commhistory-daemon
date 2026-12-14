/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#ifndef SUPERSEDE_H
#define SUPERSEDE_H

#include <CommHistory/Event>

namespace RTComLogger {

// The original message as a message superseding it leaves it, marked edited
// (the "edited" extra property). A silent one is an edit (telepathy-haze):
// only the text changes, the message keeps its place and read state.
// Otherwise the replacement takes the original's place as a new, unread
// message.
CommHistory::Event superseded(CommHistory::Event original,
                              const CommHistory::Event &replacement, bool silent);

// An edit whose original is not in the history, stored in its place: it takes
// the original's token, so later edits find it, and is marked edited.
CommHistory::Event editStandingIn(CommHistory::Event edit, const QString &originalToken);

// Whether a message deleted for everyone, found by its token, may be removed
// from the history: instant messages only.
bool removableByToken(const CommHistory::Event &event);

} // namespace RTComLogger

#endif
