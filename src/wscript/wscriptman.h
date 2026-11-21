#ifndef WSCRIPT_WSCRIPTMAN_H
#define WSCRIPT_WSCRIPTMAN_H

#include "common.h"

class cWScriptProcess;
class cWScriptMission;

// Singly linked list of script processes, chained through cWScriptProcess::Next. Size 0x4.
class cProcessList {
public:
    cProcessList();
    ~cProcessList();

    void deleteAll();
    void unloadSection(unsigned int sectionId);
    void addProcess(cWScriptProcess* process);
    void appendProcess(cWScriptProcess* process);
    void addProcess(cWScriptMission* mission);
    bool removeProcess(cWScriptProcess* process);
    cWScriptProcess* removeHead();
    int getCount() const;
    cWScriptProcess* findProcess(unsigned int processId) const;
    cWScriptProcess* findProcess(const char* name) const;
    cWScriptMission* findMission(unsigned int processId) const;
    cWScriptMission* findMission(const char* name) const;
    bool findProcess(cWScriptProcess* process) const;

    cWScriptProcess* getHead() const { return List; }

    /* 0x0 */ cWScriptProcess* List;
};

#endif /* WSCRIPT_WSCRIPTMAN_H */
