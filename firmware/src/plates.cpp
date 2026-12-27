// SPDX-License-Identifier: GPL-3.0-only
// Letters of the plates of 2024 and 2025: see ../plates. Words and phrases of the 2023 plates come from
// Code/Code.ino (AWSW, GPL-3.0). Their letters are taken from those words and from the photos in
// Code/Images/; filler letters that are not known for certain are dots.
#include "plates.h"

#include <stdlib.h>
#include <string.h>

#include <algorithm>

// clang-format off
const Plate plates[PLATE_COUNT] = {
    {"de2025", "AWSW Deutsch", 16,
     {"ALARMGEBURTSTAGW", "MÜLLAUTOFEIERTAG", "AFORMEL1DOWNLOAD", "WLANUPDATERAUSES",
      "BRINGENISTGELBER", "SACKZEITZWANZIGF", "HALBGURLAUBGENAU", "ZEHNWERKSTATTZUM",
      "FÜNFRISEURZOCKEN", "WORDCLOCKVIERTEL", "VORNEUSTARTERMIN", "NACHLHALBVSIEBEN",
      "SECHSNEUNZEHNELF", "EINSDREIVIERZWEI", "ACHTZWÖLFÜNFUUHR", "S+1234OKMINUTENW"},
     "4:ES 5:IST",
     {"15:ZWÖLF", "14:EINS", "14:ZWEI", "14:DREI", "14:VIER",
      "15:FÜNF", "13:SECHS", "12:SIEBEN", "15:ACHT", "13:NEUN",
      "13:ZEHN", "13:ELF", "15:ZWÖLF"},
     "14:EIN",
     {"* 15:UHR", "9:FÜNF 12:NACH *", "8:ZEHN 12:NACH *",
      "10:VIERTEL 12:NACH *", "6:ZWANZIG 12:NACH *", "9:FÜNF 11:VOR 12:HALB +",
      "12:HALB +", "9:FÜNF 12:NACH 12:HALB +", "6:ZWANZIG 11:VOR +",
      "10:VIERTEL 11:VOR +", "8:ZEHN 11:VOR +", "9:FÜNF 11:VOR +"},
     {"16:+ 16:1 16:MINUTE", "16:+ 16:2 16:MINUTEN", "16:+ 16:3 16:MINUTEN", "16:+ 16:4 16:MINUTEN"},
     "4:WLAN",
     {{"ALARM", "1:ALARM"}, {"GEBURTSTAG", "1:GEBURTSTAG"}, {"MÜLL RAUSBRINGEN", "2:MÜLL 4:RAUS 5:BRINGEN"},
      {"GELBER SACK", "5:GELBER 6:SACK"}, {"AUTO", "2:AUTO"}, {"FEIERTAG", "2:FEIERTAG"},
      {"FORMEL 1", "3:FORMEL1"}, {"URLAUB", "7:URLAUB"}, {"WERKSTATT", "8:WERKSTATT"},
      {"FRISEUR", "9:FRISEUR"}, {"ZOCKEN", "9:ZOCKEN"}, {"TERMIN", "11:TERMIN"},
      {"DOWNLOAD", "3:DOWNLOAD"}, {"UPDATE", "4:UPDATE"}, {"WLAN", "4:WLAN"},
      {"WORDCLOCK", "10:WORDCLOCK"}}},
    {"en2025", "AWSW English", 16,
     {"ITCOMETHERELUNCH", "DOWNLOADRESETIME", "NISDALARMGARBAGE", "UPDATEHALFTWENTY",
      "LEXACTLYHOLIDAYM", "AWSWTEMPERATUREA", "LQUARTERTENLDATE", "BIRTHDAYRESTARTV",
      "FIVEWORDCLOCKTOZ", "PASTDOORBELLFOUR", "TENELEVENEIGHTWO", "OTWELVEBNINEFIVE",
      "VSEVENZTHREEESIX", "ONEPO'CLOCKNDFSD", "AMXNOPWIFINOKLPM", "R+U1234KMINUTESX"},
     "1:IT 3:IS",
     {"12:TWELVE", "14:ONE", "11:TWO", "13:THREE", "10:FOUR",
      "12:FIVE", "13:SIX", "13:SEVEN", "11:EIGHT", "12:NINE",
      "11:TEN", "11:ELEVEN", "12:TWELVE"},
     nullptr,
     {"* 14:O'CLOCK", "9:FIVE 10:PAST *", "7:TEN 10:PAST *",
      "7:QUARTER 10:PAST *", "4:TWENTY 10:PAST *", "4:TWENTY 9:FIVE 10:PAST *",
      "4:HALF 10:PAST *", "4:TWENTY 9:FIVE 9:TO +", "4:TWENTY 9:TO +",
      "7:QUARTER 9:TO +", "7:TEN 9:TO +", "9:FIVE 9:TO +"},
     {"16:+ 16:1 16:MINUTE", "16:+ 16:2 16:MINUTES", "16:+ 16:3 16:MINUTES", "16:+ 16:4 16:MINUTES"},
     "15:WIFI",
     {{"COME HERE", "1:COME 1:HERE"}, {"LUNCH", "1:LUNCH"}, {"DOWNLOAD", "2:DOWNLOAD"},
      {"RESET", "2:RESET"}, {"TIME", "2:TIME"}, {"ALARM", "3:ALARM"},
      {"GARBAGE", "3:GARBAGE"}, {"UPDATE", "4:UPDATE"}, {"HOLIDAY", "5:HOLIDAY"},
      {"TEMPERATURE", "6:TEMPERATURE"}, {"DATE", "7:DATE"}, {"BIRTHDAY", "8:BIRTHDAY"},
      {"RESTART", "8:RESTART"}, {"WORDCLOCK", "9:WORDCLOCK"}, {"DOORBELL", "10:DOORBELL"},
      {"WIFI", "15:WIFI"}}},
    {"es2025", "AWSW Español", 16,
     {"VACACIONESVENSON", "LASAQUÍTIMBREDOS", "VOCHONCEUNARESET", "FECHAWSWZALARMAO",
      "REINICIARSEISDÍA", "CUATROWORDCLOCKW", "NUEVEZTRESHCINCO", "DIEZDOCEHORAWIFI",
      "SIETEACTUALIZARY", "MENOSTEMPERATURA", "ODESCARGARVEINTE", "BASURACUMPLEAÑOS",
      "CUARTOPUNTOMEDIA", "PALMUERZOSCDIEZK", "FVEINTICINCOODEM", "+S1234DFMINUTOSA"},
     "",
     {"1:SON 2:LAS 8:DOCE", "1:ES 2:LA 3:UNA", "1:SON 2:LAS 2:DOS", "1:SON 2:LAS 7:TRES", "1:SON 2:LAS 6:CUATRO",
      "1:SON 2:LAS 7:CINCO", "1:SON 2:LAS 5:SEIS", "1:SON 2:LAS 9:SIETE", "1:SON 2:LAS 3:OCHO", "1:SON 2:LAS 7:NUEVE",
      "1:SON 2:LAS 8:DIEZ", "1:SON 2:LAS 3:ONCE", "1:SON 2:LAS 8:DOCE"},
     nullptr,
     {"*", "* 9:Y 15:CINCO", "* 9:Y 14:DIEZ",
      "* 9:Y 13:CUARTO", "* 9:Y 11:VEINTE", "* 9:Y 15:VEINTICINCO",
      "* 9:Y 13:MEDIA", "+ 10:MENOS 15:VEINTICINCO", "+ 10:MENOS 11:VEINTE",
      "+ 10:MENOS 13:CUARTO", "+ 10:MENOS 14:DIEZ", "+ 10:MENOS 15:CINCO"},
     {"16:+ 16:1 16:MINUTO", "16:+ 16:2 16:MINUTOS", "16:+ 16:3 16:MINUTOS", "16:+ 16:4 16:MINUTOS"},
     "8:WIFI",
     {{"VACACIONES", "1:VACACIONES"}, {"VEN AQUÍ", "1:VEN 2:AQUÍ"}, {"TIMBRE", "2:TIMBRE"},
      {"RESET", "3:RESET"}, {"FECHA", "4:FECHA"}, {"ALARMA", "4:ALARMA"},
      {"REINICIAR", "5:REINICIAR"}, {"WORDCLOCK", "6:WORDCLOCK"}, {"HORA", "8:HORA"},
      {"WIFI", "8:WIFI"}, {"ACTUALIZAR", "9:ACTUALIZAR"}, {"TEMPERATURA", "10:TEMPERATURA"},
      {"DESCARGAR", "11:DESCARGAR"}, {"BASURA", "12:BASURA"}, {"CUMPLEAÑOS", "12:CUMPLEAÑOS"},
      {"ALMUERZO", "14:ALMUERZO"}}},
    {"fr2025", "AWSW Français", 16,
     {"ILTELECHARGEMENT", "FMAJMESTPOUBELLE", "SIXOANNIVERSAIRE", "CINQUNEQUATREDIX",
      "MINUITNEUFTROISK", "MIDIDATESEPTAWSW", "REDEMARRAGEDOUZE", "VIENSDEUXMALARME",
      "FHUITONZEUHEURES", "SONNETTEIETMOINS", "BTEMPERATUREPILE", "QUARTDIXVACANCES",
      "IWORDCLOCKMDEMIE", "VINGT-CINQNTABLE", "TEMPSWIFIXNOKICI", "P+U1234KMINUTESC"},
     "1:IL 2:EST",
     {"5:MINUIT", "4:UNE 9:HEURE", "8:DEUX 9:HEURES", "5:TROIS 9:HEURES", "4:QUATRE 9:HEURES",
      "4:CINQ 9:HEURES", "3:SIX 9:HEURES", "6:SEPT 9:HEURES", "9:HUIT 9:HEURES", "5:NEUF 9:HEURES",
      "4:DIX 9:HEURES", "9:ONZE 9:HEURES", "6:MIDI"},
     nullptr,
     {"*", "* 14:CINQ", "* 12:DIX",
      "* 10:ET#2 12:QUART", "* 14:VINGT", "* 14:VINGT-CINQ",
      "* 10:ET#2 13:DEMIE", "+ 10:MOINS 14:VINGT-CINQ", "+ 10:MOINS 14:VINGT",
      "+ 10:MOINS 12:QUART", "+ 10:MOINS 12:DIX", "+ 10:MOINS 14:CINQ"},
     {"16:+ 16:1 16:MINUTE", "16:+ 16:2 16:MINUTES", "16:+ 16:3 16:MINUTES", "16:+ 16:4 16:MINUTES"},
     "15:WIFI",
     {{"TELECHARGEMENT", "1:TELECHARGEMENT"}, {"MAJ", "2:MAJ"}, {"POUBELLE", "2:POUBELLE"},
      {"ANNIVERSAIRE", "3:ANNIVERSAIRE"}, {"DATE", "6:DATE"}, {"REDEMARRAGE", "7:REDEMARRAGE"},
      {"VIENS ICI", "8:VIENS 15:ICI"}, {"ALARME", "8:ALARME"}, {"SONNETTE", "10:SONNETTE"},
      {"TEMPERATURE", "11:TEMPERATURE"}, {"PILE", "11:PILE"}, {"VACANCES", "12:VACANCES"},
      {"WORDCLOCK", "13:WORDCLOCK"}, {"TABLE", "14:TABLE"}, {"TEMPS", "15:TEMPS"},
      {"WIFI", "15:WIFI"}}},
    {"it2025", "AWSW Italiano", 16,
     {"AGGIORNAMENTORAZ", "VIENIWIFIVACANZA", "FAWSWRICOMINCIAM", "SONOALLARMEDATAS",
      "TEMPOCAMPANELLOA", "COMPLEANNOXDUEÈL", "SETTESEIL'UNATRE", "QUATTROUNDICIQUI",
      "DODICICINQUENOVE", "DIECIOTTOPRANZOC", "JRIPRISTINAOMENO", "ETRENTACINQUEKUN",
      "TEMPERATURADIECI", "ZQUARTOWORDCLOCK", "KVENTICINQUECSVR", "V+D1234BMINUTIAW"},
     "",
     {"4:SONO 6:LE 9:DODICI", "6:È 7:L'UNA", "4:SONO 6:LE 6:DUE", "4:SONO 6:LE 7:TRE", "4:SONO 6:LE 8:QUATTRO",
      "4:SONO 6:LE 9:CINQUE", "4:SONO 6:LE 7:SEI", "4:SONO 6:LE 7:SETTE", "4:SONO 6:LE 10:OTTO", "4:SONO 6:LE 9:NOVE",
      "4:SONO 6:LE 10:DIECI", "4:SONO 6:LE 8:UNDICI", "4:SONO 6:LE 9:DODICI"},
     nullptr,
     {"*", "* 12:E#1 15:CINQUE", "* 12:E#1 13:DIECI",
      "* 12:E#1 12:UN 14:QUARTO", "* 12:E#1 15:VENTI", "* 12:E#1 15:VENTICINQUE",
      "* 12:E#1 12:TRENTA", "* 12:E#1 12:TRENTACINQUE", "+ 11:MENO 15:VENTI",
      "+ 11:MENO 12:UN 14:QUARTO", "+ 11:MENO 13:DIECI", "+ 11:MENO 15:CINQUE"},
     {"16:+ 16:1 16:MINUTI", "16:+ 16:2 16:MINUTI", "16:+ 16:3 16:MINUTI", "16:+ 16:4 16:MINUTI"},
     "2:WIFI",
     {{"AGGIORNAMENTO", "1:AGGIORNAMENTO"}, {"ORA", "1:ORA"}, {"VIENI QUI", "2:VIENI 8:QUI"},
      {"WIFI", "2:WIFI"}, {"VACANZA", "2:VACANZA"}, {"RICOMINCIA", "3:RICOMINCIA"},
      {"ALLARME", "4:ALLARME"}, {"DATA", "4:DATA"}, {"TEMPO", "5:TEMPO"},
      {"CAMPANELLO", "5:CAMPANELLO"}, {"COMPLEANNO", "6:COMPLEANNO"}, {"PRANZO", "10:PRANZO"},
      {"RIPRISTINA", "11:RIPRISTINA"}, {"TEMPERATURA", "13:TEMPERATURA"}, {"WORDCLOCK", "14:WORDCLOCK"}}},
    {"nl2025", "AWSW Nederlands", 16,
     {"HETALARMDOWNLOAD", "UPDATEAFVALRESET", "LUNCHISDEURBELLX", "KOMKWARTVAKANTIE",
      "TIJDAWSWHIERHALF", "VERJAARDAGDATUMG", "TIENVIJFHERSTART", "EWIFIWORDCLOCKTV",
      "OVERRVOORNHALFBU", "XACHTIENEGENVIER", "ELFZESVIJFZEVENO", "TWAALFTWEEDRIEEN",
      "ZTEMPERATUUREUUR", "OXEPOACSOEPNDFSD", "AMXNOPXIAINOKLPM", "R+U1234KMINUTENX"},
     "1:HET 3:IS",
     {"12:TWAALF", "12:EEN", "12:TWEE", "12:DRIE", "10:VIER",
      "11:VIJF", "11:ZES", "11:ZEVEN", "10:ACHT", "10:NEGEN",
      "10:TIEN", "11:ELF", "12:TWAALF"},
     nullptr,
     {"* 13:UUR#2", "7:VIJF 9:OVER *", "7:TIEN 9:OVER *",
      "4:KWART 9:OVER *", "7:TIEN 9:VOOR 9:HALF +", "7:VIJF 9:VOOR 9:HALF +",
      "9:HALF +", "7:VIJF 9:OVER 9:HALF +", "7:TIEN 9:OVER 9:HALF +",
      "4:KWART 9:VOOR +", "7:TIEN 9:VOOR +", "7:VIJF 9:VOOR +"},
     {"16:+ 16:1 16:MINUTEN", "16:+ 16:2 16:MINUTEN", "16:+ 16:3 16:MINUTEN", "16:+ 16:4 16:MINUTEN"},
     "8:WIFI",
     {{"ALARM", "1:ALARM"}, {"DOWNLOAD", "1:DOWNLOAD"}, {"UPDATE", "2:UPDATE"},
      {"AFVAL", "2:AFVAL"}, {"RESET", "2:RESET"}, {"LUNCH", "3:LUNCH"},
      {"DEURBEL", "3:DEURBEL"}, {"KOM HIER", "4:KOM 5:HIER"}, {"VAKANTIE", "4:VAKANTIE"},
      {"TIJD", "5:TIJD"}, {"VERJAARDAG", "6:VERJAARDAG"}, {"DATUM", "6:DATUM"},
      {"HERSTART", "7:HERSTART"}, {"WIFI", "8:WIFI"}, {"WORDCLOCK", "8:WORDCLOCK"},
      {"TEMPERATUUR", "13:TEMPERATUUR"}}},
    {"sv2025", "AWSW Svenska", 16,
     {"KLOCKANYÄRELADDA", "TEMPERATURNERCFS", "FÖDELSEDAGIKVART", "HALVLARMLUNCHTID",
      "KOMSEMESTEREXAKT", "DÖRRKLOCKAHÖGTID", "TAWSWLKMWIFIPOKM", "CGESWORDCLOCKTIO",
      "TJUGOFEMCÖVERHIT", "TILLHALVIFYRASEX", "ÅTERSTÄLLNINGTRE", "TIOSJUTOLVNIOFEM",
      "ÅTTAXETTVÅELVAQX", "OFDSZRESETHUTIME", "UIPODFHLUPDATECJ", "V+X1234AMINUTERG"},
     "1:KLOCKAN 1:ÄR",
     {"12:TOLV", "13:ETT", "13:TVÅ", "11:TRE", "10:FYRA",
      "12:FEM", "10:SEX", "12:SJU", "13:ÅTTA", "12:NIO",
      "12:TIO", "13:ELVA", "12:TOLV"},
     nullptr,
     {"*", "9:FEM 9:ÖVER *", "8:TIO 9:ÖVER *",
      "3:KVART 9:ÖVER *", "9:TJUGO 9:ÖVER *", "9:FEM 10:I#1 10:HALV +",
      "10:HALV +", "9:FEM 9:ÖVER 10:HALV +", "9:TJUGO 10:I#1 +",
      "3:KVART 10:I#1 +", "8:TIO 10:I#1 +", "9:FEM 10:I#1 +"},
     {"16:+ 16:1 16:MINUT", "16:+ 16:2 16:MINUTER", "16:+ 16:3 16:MINUTER", "16:+ 16:4 16:MINUTER"},
     "7:WIFI",
     {{"LADDA NER", "1:LADDA 2:NER"}, {"TEMPERATUR", "2:TEMPERATUR"}, {"FÖDELSEDAG", "3:FÖDELSEDAG"},
      {"LARM", "4:LARM"}, {"LUNCH", "4:LUNCH"}, {"TID", "4:TID"},
      {"KOM HIT", "5:KOM 9:HIT"}, {"SEMESTER", "5:SEMESTER"}, {"EXAKT", "5:EXAKT"},
      {"DÖRRKLOCKA", "6:DÖRRKLOCKA"}, {"HÖGTID", "6:HÖGTID"}, {"WIFI", "7:WIFI"},
      {"WORDCLOCK", "8:WORDCLOCK"}, {"ÅTERSTÄLLNING", "11:ÅTERSTÄLLNING"}, {"RESET", "14:RESET"},
      {"UPDATE", "15:UPDATE"}}},
    {"pl2024", "AWSW Polski", 16,
     {"RESETEMPERATURAE", "RWOLNEUPDATEJEST", "AURODZINYŚMIECIX", "WAKACJEALARMWPÓŁ",
      "SDATAXCZASOBIADE", "DWADZIEŚCIATWIFI", "KWADRANSDZWONEKV", "PIĘĆDZIESIĘĆAWSW",
      "POBIERZWORDCLOCK", "DOKŁĄDNIEPODEJDŹ", "DRUGAPIĄTASZÓSTA", "SIÓDMADZIESIĄTAN",
      "JEDENASTACZWARTA", "DZIEWIĄTATRZECIA", "PIERWSZADWUNASTA", "ÓSMAP+U1234TMINJ"},
     "2:JEST",
     {"15:DWUNASTA", "15:PIERWSZA", "11:DRUGA", "14:TRZECIA", "13:CZWARTA",
      "11:PIĄTA", "11:SZÓSTA", "12:SIÓDMA", "16:ÓSMA", "14:DZIEWIĄTA",
      "12:DZIESIĄTA", "13:JEDENASTA", "15:DWUNASTA"},
     nullptr,
     {"*", "8:PIĘĆ 10:PO *", "8:DZIESIĘĆ 10:PO *",
      "7:KWADRANS 10:PO *", "6:DWADZIEŚCIA 10:PO *", "6:DWADZIEŚCIA 8:PIĘĆ 10:PO *",
      "4:WPÓŁ 10:DO +", "5:ZA 6:DWADZIEŚCIA 8:PIĘĆ +", "5:ZA 6:DWADZIEŚCIA +",
      "5:ZA 7:KWADRANS +", "5:ZA 8:DZIESIĘĆ +", "5:ZA 8:PIĘĆ +"},
     {"16:+ 16:1 16:MIN", "16:+ 16:2 16:MIN", "16:+ 16:3 16:MIN", "16:+ 16:4 16:MIN"},
     "6:WIFI",
     {{"RESET", "1:RESET"}, {"TEMPERATURA", "1:TEMPERATURA"}, {"WOLNE", "2:WOLNE"},
      {"UPDATE", "2:UPDATE"}, {"URODZINY", "3:URODZINY"}, {"ŚMIECI", "3:ŚMIECI"},
      {"WAKACJE", "4:WAKACJE"}, {"ALARM", "4:ALARM"}, {"DATA", "5:DATA"},
      {"CZAS", "5:CZAS"}, {"OBIAD", "5:OBIAD"}, {"WIFI", "6:WIFI"},
      {"DZWONEK", "7:DZWONEK"}, {"POBIERZ", "9:POBIERZ"}, {"WORDCLOCK", "9:WORDCLOCK"},
      {"PODEJDŹ", "10:PODEJDŹ"}}},
    {"de2023", "AWSW Deutsch (2023)", 8,
     {"ESHIST.WLANZEITX", "ZWANZIGHALBOZEHN", "FÜNFVIERTELTNACH", "VOREHALBDZEHNELF",
      "ZWEIDREINEUNVIER", "ACHTEINSECHSFÜNF", "SIEBENZWÖLF..UHR", ".+.1234.MINUTEN."},
     "1:ES 1:IST",
     {"7:ZWÖLF", "6:EINS", "5:ZWEI", "5:DREI", "5:VIER",
      "6:FÜNF", "6:SECHS", "7:SIEBEN", "6:ACHT", "5:NEUN",
      "4:ZEHN", "4:ELF", "7:ZWÖLF"},
     "6:EIN",
     {"* 7:UHR", "3:FÜNF 3:NACH *", "2:ZEHN 3:NACH *",
      "3:VIERTEL 3:NACH *", "2:ZWANZIG 3:NACH *", "3:FÜNF 4:VOR 4:HALB +",
      "4:HALB +", "3:FÜNF 3:NACH 4:HALB +", "2:ZWANZIG 4:VOR +",
      "3:VIERTEL 4:VOR +", "2:ZEHN 4:VOR +", "3:FÜNF 4:VOR +"},
     {"8:+ 8:1 8:MINUTE", "8:+ 8:2 8:MINUTEN", "8:+ 8:3 8:MINUTEN", "8:+ 8:4 8:MINUTEN"},
     "1:WLAN",
     {{"WLAN", "1:WLAN"}, {"ZEIT", "1:ZEIT"}}},
    {"en2023", "AWSW English (2023)", 8,
     {"IT.ISWIFIHALFTEN", "TWENTYFIVE.TIME.", ".QUARTER..PASTO.", "FIVETWO.THREETEN",
      "ELEVENTWELVEFOUR", "SEVENEIGHTSIX...", "NINEONE.O'CLOCK.", ".+.1234.MINUTES."},
     "1:IT 1:IS",
     {"5:TWELVE", "7:ONE", "4:TWO", "4:THREE", "5:FOUR",
      "4:FIVE", "6:SIX", "6:SEVEN", "6:EIGHT", "7:NINE",
      "4:TEN", "5:ELEVEN", "5:TWELVE"},
     nullptr,
     {"* 7:O'CLOCK", "2:FIVE 3:PAST *", "1:TEN 3:PAST *",
      "1:A 3:QUARTER 3:PAST *", "2:TWENTY 3:PAST *", "2:TWENTY 2:FIVE 3:PAST *",
      "1:HALF 3:PAST *", "2:TWENTY 2:FIVE 3:TO +", "2:TWENTY 3:TO +",
      "1:A 3:QUARTER 3:TO +", "1:TEN 3:TO +", "2:FIVE 3:TO +"},
     {"8:+ 8:1 8:MINUTE", "8:+ 8:2 8:MINUTES", "8:+ 8:3 8:MINUTES", "8:+ 8:4 8:MINUTES"},
     "1:WIFI",
     {{"WIFI", "1:WIFI"}, {"TIME", "2:TIME"}}},
    {"nl2023", "AWSW Nederlands (2023)", 8,
     {"HET.IS......VIJF", "TIEN.KWART.OVER.", ".WIFI.......VOOR", ".HALF.ACHTEENZES",
      "TIENTWAALFZEVEN.", "NEGENELFDRIEVIJF", ".TWEE.VIER..UUR.", ".+.1234.MINUTEN."},
     "1:HET 1:IS",
     {"5:TWAALF", "4:EEN", "7:TWEE", "6:DRIE", "7:VIER",
      "6:VIJF", "4:ZES", "5:ZEVEN", "4:ACHT", "6:NEGEN",
      "5:TIEN", "6:ELF", "5:TWAALF"},
     nullptr,
     {"* 7:UUR", "1:VIJF 2:OVER *", "2:TIEN 2:OVER *",
      "2:KWART 2:OVER *", "2:TIEN 3:VOOR 4:HALF +", "1:VIJF 3:VOOR 4:HALF +",
      "4:HALF +", "1:VIJF 2:OVER 4:HALF +", "2:TIEN 2:OVER 4:HALF +",
      "2:KWART 3:VOOR +", "2:TIEN 3:VOOR +", "1:VIJF 3:VOOR +"},
     {"8:+ 8:1 8:MINUTEN", "8:+ 8:2 8:MINUTEN", "8:+ 8:3 8:MINUTEN", "8:+ 8:4 8:MINUTEN"},
     "3:WIFI",
     {{"WIFI", "3:WIFI"}}},
    {"sv2023", "AWSW Svenska (2023)", 8,
     {"KLOCKAN..ÄR.WIFI", ".......KVART....", "TJUGOTIORESETFEM", "ÖVER..........I.",
      "HALV..NIOTREÅTTA", "SJUETTIO.TOLVTVÅ", "ELVASEXFYRAFEM..", ".+.1234.MINUTER."},
     "1:KLOCKAN 1:ÄR",
     {"6:TOLV", "6:ETT", "6:TVÅ", "5:TRE", "7:FYRA",
      "7:FEM", "7:SEX", "6:SJU", "5:ÅTTA", "5:NIO",
      "6:TIO", "7:ELVA", "6:TOLV"},
     nullptr,
     {"*", "3:FEM 4:ÖVER *", "3:TIO 4:ÖVER *",
      "2:KVART 4:ÖVER *", "3:TJUGO 4:ÖVER *", "3:FEM 4:I 5:HALV +",
      "5:HALV +", "3:FEM 4:ÖVER 5:HALV +", "3:TJUGO 4:I +",
      "2:KVART 4:I +", "3:TIO 4:I +", "3:FEM 4:I +"},
     {"8:+ 8:1 8:MINUT", "8:+ 8:2 8:MINUTER", "8:+ 8:3 8:MINUTER", "8:+ 8:4 8:MINUTER"},
     "1:WIFI",
     {{"WIFI", "1:WIFI"}, {"RESET", "3:RESET"}}},
};
// clang-format on

namespace {

int utf8Length(const char *text, size_t bytes) {
    return std::count_if(text, text + bytes, [](char c) { return (c & 0xC0) != 0x80; });
}

struct Position {
    int row, column, length;
};

// Reads the word at `words` and moves the pointer behind it. False: not found, or nothing left (empty text).
bool findNext(const Plate &plate, const char *&words, Position &position, std::string &text) {
    while (*words == ' ' || *words == '*' || *words == '+') words++;  // placeholders of the hour
    const char *end = strchr(words, ' ');
    if (!end) end = words + strlen(words);
    text.assign(words, end);
    words = *end ? end + 1 : end;

    const size_t colon = text.find(':'), hash = text.find('#');
    if (colon == std::string::npos) return false;
    position.row = atoi(text.c_str()) - 1;
    const int wanted = hash == std::string::npos ? 0 : atoi(text.c_str() + hash + 1);
    const std::string letters = text.substr(colon + 1, hash == std::string::npos ? hash : hash - colon - 1);
    if (position.row < 0 || position.row >= plate.letterRows || letters.empty()) return false;

    const char *row = plate.grid[position.row];
    int found = 0;
    for (const char *at = row; (at = strstr(at, letters.c_str())); at++) {
        found++;
        if (found == std::max(wanted, 1)) position.column = utf8Length(row, at - row);
    }
    position.length = utf8Length(letters.c_str(), letters.size());
    text = letters;
    return wanted ? found >= wanted : found == 1;
}

}  // namespace

int extraWordCount(const Plate &plate) {
    int count = 0;
    while (count < 16 && plate.extra[count].name) count++;
    return count;
}

bool findWords(const Plate &plate, const char *words, Mask &mask, std::string *missing) {
    bool complete = true;
    const int height = SIZE / plate.letterRows;
    while (*words) {
        Position position;
        std::string text;
        if (!findNext(plate, words, position, text)) {
            if (text.empty()) continue;
            if (missing) *missing = text;
            complete = false;
            continue;
        }
        const uint16_t bits = ((1u << position.length) - 1) << position.column;
        for (int i = 0; i < height; i++) mask.rows[position.row * height + i] |= bits;
    }
    return complete;
}

std::vector<const char *> timeWords(const Plate &plate, int hour, int minute, bool singleMinutes) {
    const char *step = plate.steps[minute / 5];
    hour = (hour + (strchr(step, '+') ? 1 : 0)) % 24;
    if (hour > 12) hour -= 12;
    const bool sharp = hour == 1 && minute < 5 && plate.oneOClock;
    std::vector<const char *> words{plate.always, sharp ? plate.oneOClock : plate.hours[hour], step};
    if (singleMinutes && minute % 5) words.push_back(plate.minutes[minute % 5 - 1]);
    return words;
}

Mask timeMask(const Plate &plate, int hour, int minute, bool singleMinutes) {
    Mask mask;
    for (const char *words : timeWords(plate, hour, minute, singleMinutes)) findWords(plate, words, mask);
    return mask;
}

std::string readWords(const Plate &plate, const std::vector<const char *> &lists) {
    std::vector<std::pair<int, std::string>> found;
    for (const char *words : lists) {
        Position position;
        std::string text;
        while (*words)
            if (findNext(plate, words, position, text)) found.emplace_back(position.row * SIZE + position.column, text);
    }
    std::sort(found.begin(), found.end());
    std::string sentence;
    for (const auto &word : found) sentence += (sentence.empty() ? "" : " ") + word.second;
    return sentence;
}
