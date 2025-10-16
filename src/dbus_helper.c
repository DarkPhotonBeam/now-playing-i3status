#include <stdio.h>
#include <playerctl/playerctl.h>

#include "file_writer.h"

void get_status_and_update_file() {
    GError *error = NULL;
    GList *list = playerctl_list_players(&error);
    for (const GList *curr = list; curr != NULL; curr = curr->next) {
        PlayerctlPlayerName *name = curr->data;
        PlayerctlPlayer *p = playerctl_player_new_from_name(name, &error);
        if (error != NULL) {
            printf("error getting player name\n");
            g_error_free(error);
            error = NULL;
        }
        char *artist = (char *) playerctl_player_get_artist(p, &error);
        if (error != NULL) {
            printf("error getting artist\n");
            g_error_free(error);
            error = NULL;
        }
        char *title = (char *) playerctl_player_get_title(p, &error);
        if (error != NULL) {
            printf("error getting title\n");
            g_error_free(error);
            error = NULL;
        }
        PlayerctlPlaybackStatus status;
        g_object_get(G_OBJECT(p), "playback-status", &status, NULL);
        FILE *file = open_file();
        if (status == PLAYERCTL_PLAYBACK_STATUS_PLAYING) {
            fprintf(file, "%s - %s\n", title, artist);
        } else {
            fprintf(file, "No media playing");
        }
        fclose(file);
        g_object_unref(p);
        g_free(artist);
        g_free(title);
    }
    g_list_free_full(list, (GDestroyNotify) playerctl_player_name_free);
}
