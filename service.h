#pragma once

int common_main(int argc, char* argv[]);

#ifdef _WIN32

bool IsService();
bool IsServiceStopRequested();
void ServiceStartupProgress(unsigned int percent);
void ServiceStartupFinished();

#else

inline bool IsService()
{
    return false;
}

inline bool IsServiceStopRequested()
{
    return false;
}

inline void ServiceStartupProgress(unsigned int)
{
}

inline void ServiceStartupFinished()
{
}

#endif
