#ifndef D2RE_FOG_LINKNAMES_H
#define D2RE_FOG_LINKNAMES_H

/* FIT: the compiler orders uninitialised variables by a hash of their names. These suffixes, found by search, give 1.10's order in LogManager.cpp;
   the real names are not known. Every other suffix is out: no byte needs it.
   `= 0` (order of definition) does not help here: the locks and lists with a constructor stand between the plain variables. */

#define sgtMessages sgtMessages_jynh
#define sgdwLogCreateTick sgdwLogCreateTick_bch6
#define sghLogThread sghLogThread_wrx3
#define sgpLogFile sgpLogFile_lf1g
#define sgnMessageBytes sgnMessageBytes_rvdm
#define sgfStopThread sgfStopThread_osm
#define sgdwLogThreadId sgdwLogThreadId_ej
#define sgnMessages sgnMessages_sni
#define sgtFileLock sgtFileLock_ug6k
#define sgdwLogUsed sgdwLogUsed_bt
#define s_LastFileName s_LastFileName_v
#define sgfLogStartLine sgfLogStartLine_cqrp
#define sgtLogStartTime sgtLogStartTime_ejg

#endif
