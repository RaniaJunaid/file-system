#ifndef INFO_OPS_H
#define INFO_OPS_H

#include "ofs_instance.h"
#include "ofs_types.h"

bool get_stats(OFSInstance& fs, FSStats& stats);
const char* get_error_message(int error_code);

#endif