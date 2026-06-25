#ifndef FS_LOAD_H
#define FS_LOAD_H

#include "ofs_instance.h"
#include <string>


bool fs_load(OFSInstance& fs);

bool load_user_table(OFSInstance& fs);

bool load_inode_table(OFSInstance& fs);

bool load_free_blocks_bitmap(OFSInstance& fs);

#endif 
