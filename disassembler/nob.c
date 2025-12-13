#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX

#include "nob.h"

#define SRC_FOLDER "src"
#define BIN_FOLDER "bin"

static bool walk_directory(
    File_Paths *dirs,
    File_Paths *c_sources,
    const char *path)
{
    DIR *dir = opendir(path);
    if (!dir)
    {
        nob_log(ERROR, "Could not open directory %s: %s", path, strerror(errno));
        return false;
    }

    errno = 0;
    struct dirent *ent;
    while (ent = readdir(dir))
    {
        if (*ent->d_name == '.')
            continue;

        size_t temp = temp_save();
        const char *p = temp_sprintf("%s/%s", path, ent->d_name);

        String_View sv = sv_from_cstr(p);
        File_Type type = get_file_type(p);
        if (type == FILE_DIRECTORY)
        {
            if (dirs)
                da_append(dirs, p);
            if (!walk_directory(dirs, c_sources, p))
            {
                closedir(dir);
                return false;
            }
            continue;
        }

        if (sv_end_with(sv, ".c"))
        {
            da_append(c_sources, p);
        }
        else
        {
            temp_rewind(temp);
        }
    }
    closedir(dir);
    return true;
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    File_Paths dirs = {0};
    File_Paths c_sources = {0};

    mkdir_if_not_exists(BIN_FOLDER);

    if (!walk_directory(&dirs, &c_sources, SRC_FOLDER))
        return 1;
    
    Cmd cmd = {0};
    nob_cmd_append(&cmd, "cc", "-g", "-I", "include", "-o", BIN_FOLDER "/" "disassembler");

    for (size_t i = 0; i < c_sources.count; i++) {
        nob_cmd_append(&cmd, c_sources.items[i]);
    }

    if (!nob_cmd_run(&cmd))
        return 1;

    return 0;
}
