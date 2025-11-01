// clang-format off
#define LAYOUT_LR(                                                                        \
      L00 , L01  , L02  , L03  , L04  , L05 ,   R00 , R01  , R02  , R03  , R04  , R05  ,  \
      L06 , L07  , L08  , L09  , L10  , L11 ,   R06 , R07  , R08  , R09  , R10  , R11  ,  \
      L12 , L13  , L14  , L15  , L16  , L17 ,   R12 , R13  , R14  , R15  , R16  , R17  ,  \
      L18 , L19  , L20  , L21  , L22  , L23 ,   R18 , R19  , R20  , R21  , R22  , R23  ,  \
                   L24 ,  L25  ,                                    R24  , R25  ,         \
                                 LT1  , LT2 ,   RT1 , RT2  ,                              \
                                 LT3  , LT4 ,   RT3 , RT4  ,                              \
                                 LT5  , LT6 ,   RT5 , RT6                                 \
)                                                                                         \
LAYOUT(                                                                                   \
      L00 , L01  , L02  , L03  , L04  , L05 ,   R00 , R01  , R02  , R03  , R04  , R05  ,  \
      L06 , L07  , L08  , L09  , L10  , L11 ,   R06 , R07  , R08  , R09  , R10  , R11  ,  \
      L12 , L13  , L14  , L15  , L16  , L17 ,   R12 , R13  , R14  , R15  , R16  , R17  ,  \
      L18 , L19  , L20  , L21  , L22  , L23 ,   R18 , R19  , R20  , R21  , R22  , R23  ,  \
                          LT1  , LT2 , LT4 ,    RT3 , RT1  , RT2                          \
)
// clang-format on

#include "cshuaimin.c"
