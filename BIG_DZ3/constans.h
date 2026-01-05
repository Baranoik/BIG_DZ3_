#ifndef CONSTANS_H_
#define CONSTANS_H_



//                                                 желтый
#define SETUP_BASE_COLOR std::cout<<"\033[33m";
//                                                 красный
#define ERROR_COLOR std::cout<<"\033[91m";
//                                                 сборос к обычным настройкам
#define ANCOLORING std::cout<<"\033[0m";
//                                                 обработчик ошибок
#define ERROR(txt) \
    do { \
        ERROR_COLOR; \
        std::cout << "ERROR :: " << txt << std::endl; \
        ANCOLORING; \
        std::terminate(); \
    } while(0)

#define BASE_GOLD 200    
#define OUTPUT_WIDTH 36
#define LENGHT_OF_MAX_PLAER_GOLD_STR 5
#define LENGHT_OF_MAX_HERO_INT_STR 3
#define SQUAD_SIZE 4
#define ROLE_LENGH 7
#define ARR_LENGH_OF_NAME_PARTS 10
#define NAME_LENGH 15

#define BASE_DMG 2
#define BASE_HP 15
#define BASE_MANA 10


//                                                 ===========================================

#define WARIOR_BASE_ARMOR 2
#define WARLOK_BASE_ARMOR 0
#define RANGER_BASE_ARMOR 2
#define CLERIK_BASE_ARMOR 1
//                                                 ===========================================

#define WARIOR_ARMOR_MULTYPLAER 2
#define WARLOK_ARMOR_MULTYPLAER 1
#define RANGER_ARMOR_MULTYPLAER 1
#define CLERIK_ARMOR_MULTYPLAER 1
//                                                 ===========================================

#define WARIOR_BASE_HP 3
#define WARLOK_BASE_HP 1
#define RANGER_BASE_HP 2
#define CLERIK_BASE_HP 1
//                                                 ===========================================

#define WARIOR_HPBAR_MULTYPLAER 2
#define WARLOK_HPBAR_MULTYPLAER 1
#define RANGER_HPBAR_MULTYPLAER 1
#define CLERIK_HPBAR_MULTYPLAER 2
//                                                 ===========================================

#define WARIOR_BASE_MANA 1
#define WARLOK_BASE_MANA 2
#define RANGER_BASE_MANA 3
#define CLERIK_BASE_MANA 4
//                                                 ===========================================

#define WARIOR_MANA_MULTYPLAER 1
#define WARLOK_MANA_MULTYPLAER 5
#define RANGER_MANA_MULTYPLAER 1
#define CLERIK_MANA_MULTYPLAER 2
//                                                 ===========================================

#define WARIOR_DMG_MULTYPLAER 1.5
#define WARLOK_DMG_MULTYPLAER 1.5
#define RANGER_DMG_MULTYPLAER 3.0
#define CLERIK_DMG_MULTYPLAER 1.0

#endif // CONSTANS_H_