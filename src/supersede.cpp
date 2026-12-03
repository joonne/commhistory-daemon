/******************************************************************************
**
** This file is part of commhistory-daemon.
**
** This library is free software; you can redistribute it and/or modify it
** under the terms of the GNU Lesser General Public License version 2.1 as
** published by the Free Software Foundation.
**
******************************************************************************/

#include "supersede.h"

namespace RTComLogger {

CommHistory::Event superseded(CommHistory::Event original,
                              const CommHistory::Event &replacement, bool silent)
{
    original.setFreeText(replacement.freeText());
    if (!silent) {
        original.setStartTime(replacement.startTime());
        original.setIsRead(false);
    }
    return original;
}

bool removableByToken(const CommHistory::Event &event)
{
    return event.isValid() && event.type() == CommHistory::Event::IMEvent;
}

} // namespace RTComLogger
