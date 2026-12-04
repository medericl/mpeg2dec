// Usage : ./player <dossier_des_pgm> [options]
// Les options:
//   --ppm : ecrit chaque image dans un dossier out_ppm/
//   --framerate <ips> : force la cadence
//   --relative_wait : attente relative au lieu de l'horloge absolue
//   --progressive : force progressive_frame = 1, pas de desentrelacement
//   --interlaced : force progressive_frame = 0, bob sur toutes les images
//   --tff / --bff : force top_field_first = 1 / 0
//   --rff / --no_rff : force repeat_first_field = 1 / 0
//   --adaptive : desentrelaceur adaptatif (partie D) au lieu du bob
//   --threshold <n> : seuil immobile / en mouvement (defaut 10)
//   --block <n> : taille des zones en pixels (defaut 16)
//   --debug : colore en rouge les zones en mouvement (debug)

#include "src/display.hh"
#include "src/logger.hh"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <filesystem>

#include <iostream>

static void print_info(const std::string & dir)
{
    const std::string path = dir + "0.pgm";
    FILE * f = fopen(path.c_str(), "rb");
    if (f == NULL)
        return;

    int w = 0;
    int h = 0;
    int maxval = 0;

    int check = fscanf(f, "P5 %d %d %d", &w, &h, &maxval);
    fclose(f);
    if (check != 3) {
        return;
    }

    int yh = h * 2 / 3;
    printf("pgm : %d x %d \n", w, h);
    printf("image : %d x %d\n", w, yh);
    printf("chroma (U, V) : %d x %d \n\n", w / 2, h - yh);
}

int main(int argc, char ** argv)
{
    if (argc < 2)
    {
        return 1;
    }

    std::string dir = argv[1];
    if (!dir.empty() && dir.back() != '/') // accept "cnn" as well as "cnn/"
        dir += '/';
    bool to_ppm = false;
    bool relative_wait = false;
    ForcedFlags forced;
    Deinterlaceoptions deint;
    double framerate = 25; // by default if there is no logger.
    LogInfo loginfo;
    const std::string log_path = dir + "log.txt";
    if (read_logger(log_path, loginfo)) // if there is a logger
    {
        framerate = 27000000.0 / loginfo.frame_period;
    }

    // flags
    for (int i = 2; i < argc; i++)
    {
        std::string arg = argv[i];
        if (arg == "--ppm")
            to_ppm = true;
        else if (arg == "--framerate" && i + 1 < argc) {
            i++;
            framerate = atof(argv[i]);
            if (framerate <= 0)
            {
                fprintf(stderr, "invalid framerate : %s\n", argv[i]);
                return 1;
            }
        }
        else if (arg == "--relative_wait")
            relative_wait = true;
        else if (arg == "--progressive")
            forced.progressive_frame = 1;
        else if (arg == "--interlaced")
            forced.progressive_frame = 0;
        else if (arg == "--tff")
            forced.top_field_first = 1;
        else if (arg == "--bff")
            forced.top_field_first = 0;
        else if (arg == "--rff")
            forced.repeat_first_field = 1;
        else if (arg == "--no_rff")
            forced.repeat_first_field = 0;
        else if (arg == "--adaptive")
            deint.adaptive = true;
        else if (arg == "--threshold" && i + 1 < argc)
        {
            i++;
            deint.threshold = atoi(argv[i]);
            if (deint.threshold < 0 || deint.threshold > 255)
            {
                fprintf(stderr, "invalid threshold : %s (0..255)\n", argv[i]);
                return 1;
            }
        }
        else if (arg == "--block" && i + 1 < argc)
        {
            i++;
            deint.block = atoi(argv[i]);
            if (deint.block < 2 || deint.block % 2 != 0)
            {
                fprintf(stderr, "invalid block size : %s (even number >= 2)\n", argv[i]);
                return 1;
            }
        }
        else if (arg == "--debug")
            deint.show_motion = true;
        else 
        {
             fprintf(stderr, "unknown option : %s\n", arg.c_str());
            return 1;
        }
    }

    print_info(dir);

    double delay_ms = 1000.0 / framerate; 
    if (!to_ppm)
    {
        std::cout << "framerate : " << framerate << " fps\n";
        std::cout << "delay : " << delay_ms << " m\n";
        if (deint.adaptive)
            std::cout << "deinterlacer : adaptive\n";
        else
            std::cout << "deinterlacer : bob\n";
    }


    if (to_ppm)
        std::filesystem::create_directories("out_ppm"); // create a out dir

    return display(dir, delay_ms, to_ppm, relative_wait, loginfo.flags, forced, deint);
}
