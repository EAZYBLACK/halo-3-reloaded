#ifndef SAVED_GAMES_CONTENT_CATALOGUE_CLOSE_H
#define SAVED_GAMES_CONTENT_CATALOGUE_CLOSE_H

class c_content_catalogue;
struct s_file_reference;

extern "C" void content_catalogue_content_item_unmount(c_content_catalogue *catalogue, long content_item_index, bool immediate);
extern "C" bool content_catalogue_content_item_mount(c_content_catalogue *catalogue, long content_item_index, bool immediate);
extern "C" bool content_catalogue_content_item_get_game_file_reference(const c_content_catalogue *catalogue, long content_item_index,
    s_file_reference *out_file_reference);

#endif // SAVED_GAMES_CONTENT_CATALOGUE_CLOSE_H
