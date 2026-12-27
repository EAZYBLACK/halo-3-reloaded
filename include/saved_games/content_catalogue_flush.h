#ifndef SAVED_GAMES_CONTENT_CATALOGUE_FLUSH_H
#define SAVED_GAMES_CONTENT_CATALOGUE_FLUSH_H

class c_content_catalogue;
extern "C" void content_catalogue_content_item_flush(c_content_catalogue *catalogue, long content_item_index, bool synchronous);

#endif
