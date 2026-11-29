#ifndef _IEXPLORER_H_
#define _IEXPLORER_H_

#pragma once

#include "Core/Utilities/StringUtils.h"
#include <SDL3/SDL_misc.h>
#include <string>

namespace leaf {
    /* Open URL in the default web browser via SDL3 (avoids direct ShellExecuteW import in Main.exe). */
    inline bool OpenExplorer(const std::wstring& url)
    {
        if (url.empty())
            return false;
        const std::string utf8Url = StringUtils::WideToNarrow(url.c_str());
        return SDL_OpenURL(utf8Url.c_str());
    }
}

#endif // _IEXPLORER_H_