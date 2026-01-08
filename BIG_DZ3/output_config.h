#ifndef OUTPUT_CONFIG_H_
#define OUTPUT_CONFIG_H_

//                                                 желтый
#define SETUP_BASE_COLOR std::cout<<"\033[33m";
//                                                 красный
#define ERROR_COLOR std::cout<<"\033[91m";
//                                                 синий
#define SAD std::cout<<"\033[34m";
//                                                 сборос к обычным настройкам
#define ANCOLORING std::cout<<"\033[0m";

#define GOLD_OUTPUT_CRUTCH 3

#define OUTPUT_WIDTH 34
#define BASE_MESAGE_SPASE_PADING 2
#define SPACE std::cout<<"\n\n";

#define LENGHT_OF_MAX_PLAER_GOLD_STR 5
#define LENGHT_OF_MAX_HERO_INT_STR 3

//                                                 обработчик ошибок
#define ERROR(txt) \
    do { \
        ERROR_COLOR; \
        std::cout << "ERROR :: " << txt << std::endl; \
        ANCOLORING; \
        std::terminate();\
    } while(0)

#define GAME_MESSAGE(txt) \
    do { \
        SPACE;\
        ERROR_COLOR; \
        std::string message = txt; \
        if (message.length() > OUTPUT_WIDTH - 2 * BASE_MESAGE_SPASE_PADING) { \
            ERROR("GAME_MASSAGE : INVALID MASAGE LENGH : SIZE"); \
        } \
        if (message.length() % 2 == 1) { \
            ERROR("GAME_MASSAGE : INVALID MASAGE LENGH : PARITY"); \
        } \
        \
        int pading = (OUTPUT_WIDTH - message.length() - 2*BASE_MESAGE_SPASE_PADING) / 2; \
        std::cout << std::string(pading, '=') << std::string(BASE_MESAGE_SPASE_PADING, ' ') \
                  << message  \
                  << std::string(BASE_MESAGE_SPASE_PADING, ' ') << std::string(pading, '=') << "\n"; \
        SETUP_BASE_COLOR; \
        system("sleep 1"); \
        SPACE; \
    } while(0)


#endif // OUTPUT_CONFIG_H_
