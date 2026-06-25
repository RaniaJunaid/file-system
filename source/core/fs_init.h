#pragma once
#include <string>
#include "ofs_instance.h"

bool fs_init(OFSInstance& fs, const std::string& uconf_file, const std::string& omni_file);
