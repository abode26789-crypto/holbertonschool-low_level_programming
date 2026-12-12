# C - Hash tables

A hash table maps unique string keys to string values. djb2 maps keys to
buckets. Each bucket holds a linked list to handle collisions. The table
owns copies of every key and value and releases them on deletion.
