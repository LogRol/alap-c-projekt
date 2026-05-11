#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "prog1.h"

#define VERSION "1.1.2"
#define NYELV 2
#define COMMANDS 5

typedef struct {
    string nyelv;
    string filename;
    string content;
    string desc;
} NYELVTOMB;

void help(NYELVTOMB nyelv_alap[]) {
    printf("alap v%s\n\n", VERSION);
    printf("Usage: alap <template_id> [option]\n\n");
    printf("Available options:\n");
    printf("-h, --help\t\tshow this help\n");
    printf("-v, --version\t\tversion info\n");
    printf("--stdout\t\tdon't create source file, print to stdout\n\n");

    printf("Available templates:\n");

    for (int i = 0; i<NYELV; i++) {
        printf("* %s\t\t- %s [%s]\n",nyelv_alap[i].nyelv, nyelv_alap[i].desc, nyelv_alap[i].filename);
    }
}

void version() {
    printf("alap v%s\n", VERSION);
}

int nyelvCompare(string nyelvek[], string comparitive) {

    for (int i = 0; i < NYELV; i++) {

        if (strcmp(nyelvek[i], comparitive) == 0) {
            return 1;
        }
    }

    return 0;
}

int cmdCompare(string commands[], string comparitive) {

    for (int i = 0; i < COMMANDS; i++) {

        if (strcmp(commands[i], comparitive) == 0) {
            return 1;
        }
    }

    return 0;
}

NYELVTOMB* findTemplate(NYELVTOMB templates[], int count, string nyelv) {

    for (int i = 0; i < count; i++) {

        if (strcmp(templates[i].nyelv, nyelv) == 0) {
            return &templates[i];
        }
    }

    return NULL;
}

int main(int argc, string argv[])
{
    string nyelvek[NYELV] = {"c", "py"};
    string commands[COMMANDS] = {
        "-h", "--help",
        "-v", "--version",
        "--stdout"
    };

    NYELVTOMB nyelv_alap[] = {

        {
            "c",
            "alap_.c",
            "#include <stdio.h>\n\nint main()\n{\n    printf(\"hello\\n\");\n\n    return 0;\n}\n",
            "C source code"
        },

        {
            "py",
            "main.py",
            "#!/usr/bin/env python3\n\ndef main():\n    print(\"Py3\")\n\n#######################\n\nif __name__ == \"__main__\":\n    main()\n",
            "Python 3 source code"
        }

    };

    int stdout_option = 0;
    int nyelv = 0;
    string kertnyelv = "";
    string kertparancs = "";

    if (argc == 1) {
        help(nyelv_alap);
        return 0;
    }

    for (int i = 1; i < argc; i++) {

        if (nyelvCompare(nyelvek, argv[i])) {
            nyelv = 1;
            kertnyelv = argv[i];
        }

        if (cmdCompare(commands, argv[i])) {
            if (strcmp(argv[i], "--stdout") == 0) {
                stdout_option = 1;
            } else {

                kertparancs = argv[i];

            }
        }
    }

    if (nyelv == 1) {
        //egyéb parancsok lefutásának megakadályozása
        

        NYELVTOMB* t = findTemplate(nyelv_alap, NYELV, kertnyelv);

        if (t != NULL) {

            if (stdout_option == 1) {
                printf("%s\n", t->content);
            } else {

                FILE *fp = fopen(t->filename, "r");

                if (fp != NULL) {
                    printf("Error! File %s already exists.\n",t->filename);
                    return 1;
                } else {
                    fp = fopen(t->filename, "w");

                    if (fp == NULL) {
                        printf("Error when writing the file!\n");
                        return 1;
                    }

                    fprintf(fp, "%s", t->content);

                    fclose(fp);

                    printf("\"%s\" was created.\n",t->filename);
                }

                
            }
            
        }

    } else {

        if ((strcmp(kertparancs, "-h") == 0) || (strcmp(kertparancs, "--help") == 0)) {
            help(nyelv_alap);
        } else if ((strcmp(kertparancs, "-v") == 0) || (strcmp(kertparancs, "--version") == 0)) {
            version();
        }


    }

    return 0;
}