#include <stdbool.h>
#include <buffer.h>
#include <lex.h>

#define CHECK_TERMINAL(b,tk) \
    c=buffer_peek(b);\
    if( ('a'<=c&&c<='z')||('A'<=c&&c<='Z')||c=='_'||('0'<=c&&c<='9') )\
        goto name;\
    else {};


bool lex_kw_or_name(struct buffer* b, struct lex_tk* tk) {
    int16_t c;
    size_t start = b->pos;

/*st_0: (empty string) */
    c = buffer_peek(b);
    switch(c){
    case '_': buffer_consume(b); goto st_1;
    case 'd': buffer_consume(b); goto st_2;
    case 'e': buffer_consume(b); goto st_14;
    case 'f': buffer_consume(b); goto st_26;
    case 'i': buffer_consume(b); goto st_41;
    case 'l': buffer_consume(b); goto st_57;
    case 'm': buffer_consume(b); goto st_61;
    case 'n': buffer_consume(b); goto st_66;
    case 'o': buffer_consume(b); goto st_78;
    case 'r': buffer_consume(b); goto st_89;
    case 's': buffer_consume(b); goto st_98;
    case 't': buffer_consume(b); goto st_116;
    case 'u': buffer_consume(b); goto st_123;
    case 'v': buffer_consume(b); goto st_143;
    case 'y': buffer_consume(b); goto st_163;
    default:
        if( ('a'<=c && c<='z') || ('A'<=c && c<='Z') || c=='_'){
            goto name;
        }else{
            goto invalid;
        }
    }

st_1: /* _ */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK__;
    goto done;

st_2: /* d */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_3;
    case 'o': buffer_consume(b); goto st_11;
    default:
        goto name;
    }

st_3: /* de */
    c = buffer_peek(b);
    switch(c){
    case 'f': buffer_consume(b); goto st_4;
    case 'l': buffer_consume(b); goto st_7;
    default:
        goto name;
    }

st_4: /* def */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_5;
    default:
        CHECK_TERMINAL(b,tk);
        tk->tag = TK_DEF;
        goto done;
    }

st_5: /* defe */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_6;
    default:
        goto name;
    }

st_6: /* defer */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_DEFER;
    goto done;

st_7: /* del */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_8;
    default:
        goto name;
    }

st_8: /* dele */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_9;
    default:
        goto name;
    }

st_9: /* delet */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_10;
    default:
        goto name;
    }

st_10: /* delete */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_DELETE;
    goto done;

st_11: /* do */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_12;
    default:
        goto name;
    }

st_12: /* don */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_13;
    default:
        goto name;
    }

st_13: /* done */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_DONE;
    goto done;

st_14: /* e */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_15;
    case 'n': buffer_consume(b); goto st_18;
    case 'x': buffer_consume(b); goto st_21;
    default:
        goto name;
    }

st_15: /* el */
    c = buffer_peek(b);
    switch(c){
    case 's': buffer_consume(b); goto st_16;
    default:
        goto name;
    }

st_16: /* els */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_17;
    default:
        goto name;
    }

st_17: /* else */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ELSE;
    goto done;

st_18: /* en */
    c = buffer_peek(b);
    switch(c){
    case 'u': buffer_consume(b); goto st_19;
    default:
        goto name;
    }

st_19: /* enu */
    c = buffer_peek(b);
    switch(c){
    case 'm': buffer_consume(b); goto st_20;
    default:
        goto name;
    }

st_20: /* enum */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ENUM;
    goto done;

st_21: /* ex */
    c = buffer_peek(b);
    switch(c){
    case 'p': buffer_consume(b); goto st_22;
    default:
        goto name;
    }

st_22: /* exp */
    c = buffer_peek(b);
    switch(c){
    case 'o': buffer_consume(b); goto st_23;
    default:
        goto name;
    }

st_23: /* expo */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_24;
    default:
        goto name;
    }

st_24: /* expor */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_25;
    default:
        goto name;
    }

st_25: /* export */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_EXPORT;
    goto done;

st_26: /* f */
    c = buffer_peek(b);
    switch(c){
    case '3': buffer_consume(b); goto st_27;
    case '6': buffer_consume(b); goto st_29;
    case 'a': buffer_consume(b); goto st_31;
    case 'n': buffer_consume(b); goto st_35;
    case 'o': buffer_consume(b); goto st_36;
    case 'r': buffer_consume(b); goto st_38;
    default:
        goto name;
    }

st_27: /* f3 */
    c = buffer_peek(b);
    switch(c){
    case '2': buffer_consume(b); goto st_28;
    default:
        goto name;
    }

st_28: /* f32 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_F32;
    goto done;

st_29: /* f6 */
    c = buffer_peek(b);
    switch(c){
    case '4': buffer_consume(b); goto st_30;
    default:
        goto name;
    }

st_30: /* f64 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_F64;
    goto done;

st_31: /* fa */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_32;
    default:
        goto name;
    }

st_32: /* fal */
    c = buffer_peek(b);
    switch(c){
    case 's': buffer_consume(b); goto st_33;
    default:
        goto name;
    }

st_33: /* fals */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_34;
    default:
        goto name;
    }

st_34: /* false */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_FALSE;
    goto done;

st_35: /* fn */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_FN;
    goto done;

st_36: /* fo */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_37;
    default:
        goto name;
    }

st_37: /* for */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_FOR;
    goto done;

st_38: /* fr */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_39;
    default:
        goto name;
    }

st_39: /* fre */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_40;
    default:
        goto name;
    }

st_40: /* free */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_FREE;
    goto done;

st_41: /* i */
    c = buffer_peek(b);
    switch(c){
    case '1': buffer_consume(b); goto st_42;
    case '3': buffer_consume(b); goto st_44;
    case '6': buffer_consume(b); goto st_46;
    case '8': buffer_consume(b); goto st_48;
    case 'f': buffer_consume(b); goto st_49;
    case 'n': buffer_consume(b); goto st_50;
    case 's': buffer_consume(b); goto st_56;
    default:
        goto name;
    }

st_42: /* i1 */
    c = buffer_peek(b);
    switch(c){
    case '6': buffer_consume(b); goto st_43;
    default:
        goto name;
    }

st_43: /* i16 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_I16;
    goto done;

st_44: /* i3 */
    c = buffer_peek(b);
    switch(c){
    case '2': buffer_consume(b); goto st_45;
    default:
        goto name;
    }

st_45: /* i32 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_I32;
    goto done;

st_46: /* i6 */
    c = buffer_peek(b);
    switch(c){
    case '4': buffer_consume(b); goto st_47;
    default:
        goto name;
    }

st_47: /* i64 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_I64;
    goto done;

st_48: /* i8 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_I8;
    goto done;

st_49: /* if */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_IF;
    goto done;

st_50: /* in */
    c = buffer_peek(b);
    switch(c){
    case 's': buffer_consume(b); goto st_51;
    case 't': buffer_consume(b); goto st_55;
    default:
        goto name;
    }

st_51: /* ins */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_52;
    default:
        goto name;
    }

st_52: /* inse */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_53;
    default:
        goto name;
    }

st_53: /* inser */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_54;
    default:
        goto name;
    }

st_54: /* insert */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_INSERT;
    goto done;

st_55: /* int */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_INT;
    goto done;

st_56: /* is */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_IS;
    goto done;

st_57: /* l */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_58;
    default:
        goto name;
    }

st_58: /* le */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_59;
    case 't': buffer_consume(b); goto st_60;
    default:
        goto name;
    }

st_59: /* len */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_LEN;
    goto done;

st_60: /* let */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_LET;
    goto done;

st_61: /* m */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_62;
    default:
        goto name;
    }

st_62: /* ma */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_63;
    default:
        goto name;
    }

st_63: /* mat */
    c = buffer_peek(b);
    switch(c){
    case 'c': buffer_consume(b); goto st_64;
    default:
        goto name;
    }

st_64: /* matc */
    c = buffer_peek(b);
    switch(c){
    case 'h': buffer_consume(b); goto st_65;
    default:
        goto name;
    }

st_65: /* match */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_MATCH;
    goto done;

st_66: /* n */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_67;
    case 'u': buffer_consume(b); goto st_71;
    default:
        goto name;
    }

st_67: /* ne */
    c = buffer_peek(b);
    switch(c){
    case 'v': buffer_consume(b); goto st_68;
    default:
        goto name;
    }

st_68: /* nev */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_69;
    default:
        goto name;
    }

st_69: /* neve */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_70;
    default:
        goto name;
    }

st_70: /* never */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_NEVER;
    goto done;

st_71: /* nu */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_72;
    default:
        goto name;
    }

st_72: /* nul */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_73;
    default:
        goto name;
    }

st_73: /* null */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_74;
    default:
        CHECK_TERMINAL(b,tk);
        tk->tag = TK_NULL;
        goto done;
    }

st_74: /* nulla */
    c = buffer_peek(b);
    switch(c){
    case 'b': buffer_consume(b); goto st_75;
    default:
        goto name;
    }

st_75: /* nullab */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_76;
    default:
        goto name;
    }

st_76: /* nullabl */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_77;
    default:
        goto name;
    }

st_77: /* nullable */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_NULLABLE;
    goto done;

st_78: /* o */
    c = buffer_peek(b);
    switch(c){
    case 'f': buffer_consume(b); goto st_79;
    case 'p': buffer_consume(b); goto st_84;
    default:
        goto name;
    }

st_79: /* of */
    c = buffer_peek(b);
    switch(c){
    case 'f': buffer_consume(b); goto st_80;
    default:
        goto name;
    }

st_80: /* off */
    c = buffer_peek(b);
    switch(c){
    case 's': buffer_consume(b); goto st_81;
    default:
        goto name;
    }

st_81: /* offs */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_82;
    default:
        goto name;
    }

st_82: /* offse */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_83;
    default:
        goto name;
    }

st_83: /* offset */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_OFFSET;
    goto done;

st_84: /* op */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_85;
    default:
        goto name;
    }

st_85: /* opa */
    c = buffer_peek(b);
    switch(c){
    case 'q': buffer_consume(b); goto st_86;
    default:
        goto name;
    }

st_86: /* opaq */
    c = buffer_peek(b);
    switch(c){
    case 'u': buffer_consume(b); goto st_87;
    default:
        goto name;
    }

st_87: /* opaqu */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_88;
    default:
        goto name;
    }

st_88: /* opaque */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_OPAQUE;
    goto done;

st_89: /* r */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_90;
    case 'u': buffer_consume(b); goto st_95;
    default:
        goto name;
    }

st_90: /* re */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_91;
    default:
        goto name;
    }

st_91: /* ret */
    c = buffer_peek(b);
    switch(c){
    case 'u': buffer_consume(b); goto st_92;
    default:
        goto name;
    }

st_92: /* retu */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_93;
    default:
        goto name;
    }

st_93: /* retur */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_94;
    default:
        goto name;
    }

st_94: /* return */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_RETURN;
    goto done;

st_95: /* ru */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_96;
    default:
        goto name;
    }

st_96: /* run */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_97;
    default:
        goto name;
    }

st_97: /* rune */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_RUNE;
    goto done;

st_98: /* s */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_99;
    case 't': buffer_consume(b); goto st_102;
    case 'w': buffer_consume(b); goto st_111;
    default:
        goto name;
    }

st_99: /* si */
    c = buffer_peek(b);
    switch(c){
    case 'z': buffer_consume(b); goto st_100;
    default:
        goto name;
    }

st_100: /* siz */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_101;
    default:
        goto name;
    }

st_101: /* size */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_SIZE;
    goto done;

st_102: /* st */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_103;
    case 'r': buffer_consume(b); goto st_107;
    default:
        goto name;
    }

st_103: /* sta */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_104;
    default:
        goto name;
    }

st_104: /* stat */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_105;
    default:
        goto name;
    }

st_105: /* stati */
    c = buffer_peek(b);
    switch(c){
    case 'c': buffer_consume(b); goto st_106;
    default:
        goto name;
    }

st_106: /* static */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_STATIC;
    goto done;

st_107: /* str */
    c = buffer_peek(b);
    switch(c){
    case 'u': buffer_consume(b); goto st_108;
    default:
        CHECK_TERMINAL(b,tk);
        tk->tag = TK_STR;
        goto done;
    }

st_108: /* stru */
    c = buffer_peek(b);
    switch(c){
    case 'c': buffer_consume(b); goto st_109;
    default:
        goto name;
    }

st_109: /* struc */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_110;
    default:
        goto name;
    }

st_110: /* struct */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_STRUCT;
    goto done;

st_111: /* sw */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_112;
    default:
        goto name;
    }

st_112: /* swi */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_113;
    default:
        goto name;
    }

st_113: /* swit */
    c = buffer_peek(b);
    switch(c){
    case 'c': buffer_consume(b); goto st_114;
    default:
        goto name;
    }

st_114: /* switc */
    c = buffer_peek(b);
    switch(c){
    case 'h': buffer_consume(b); goto st_115;
    default:
        goto name;
    }

st_115: /* switch */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_SWITCH;
    goto done;

st_116: /* t */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_117;
    case 'y': buffer_consume(b); goto st_120;
    default:
        goto name;
    }

st_117: /* tr */
    c = buffer_peek(b);
    switch(c){
    case 'u': buffer_consume(b); goto st_118;
    default:
        goto name;
    }

st_118: /* tru */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_119;
    default:
        goto name;
    }

st_119: /* true */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_TRUE;
    goto done;

st_120: /* ty */
    c = buffer_peek(b);
    switch(c){
    case 'p': buffer_consume(b); goto st_121;
    default:
        goto name;
    }

st_121: /* typ */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_122;
    default:
        goto name;
    }

st_122: /* type */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_TYPE;
    goto done;

st_123: /* u */
    c = buffer_peek(b);
    switch(c){
    case '1': buffer_consume(b); goto st_124;
    case '3': buffer_consume(b); goto st_126;
    case '6': buffer_consume(b); goto st_128;
    case '8': buffer_consume(b); goto st_130;
    case 'i': buffer_consume(b); goto st_131;
    case 'n': buffer_consume(b); goto st_137;
    case 's': buffer_consume(b); goto st_141;
    default:
        goto name;
    }

st_124: /* u1 */
    c = buffer_peek(b);
    switch(c){
    case '6': buffer_consume(b); goto st_125;
    default:
        goto name;
    }

st_125: /* u16 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_U16;
    goto done;

st_126: /* u3 */
    c = buffer_peek(b);
    switch(c){
    case '2': buffer_consume(b); goto st_127;
    default:
        goto name;
    }

st_127: /* u32 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_U32;
    goto done;

st_128: /* u6 */
    c = buffer_peek(b);
    switch(c){
    case '4': buffer_consume(b); goto st_129;
    default:
        goto name;
    }

st_129: /* u64 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_U64;
    goto done;

st_130: /* u8 */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_U8;
    goto done;

st_131: /* ui */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_132;
    default:
        goto name;
    }

st_132: /* uin */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_133;
    default:
        goto name;
    }

st_133: /* uint */
    c = buffer_peek(b);
    switch(c){
    case 'p': buffer_consume(b); goto st_134;
    default:
        CHECK_TERMINAL(b,tk);
        tk->tag = TK_UINT;
        goto done;
    }

st_134: /* uintp */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_135;
    default:
        goto name;
    }

st_135: /* uintpt */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_136;
    default:
        goto name;
    }

st_136: /* uintptr */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_UINTPTR;
    goto done;

st_137: /* un */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_138;
    default:
        goto name;
    }

st_138: /* uni */
    c = buffer_peek(b);
    switch(c){
    case 'o': buffer_consume(b); goto st_139;
    default:
        goto name;
    }

st_139: /* unio */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_140;
    default:
        goto name;
    }

st_140: /* union */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_UNION;
    goto done;

st_141: /* us */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_142;
    default:
        goto name;
    }

st_142: /* use */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_USE;
    goto done;

st_143: /* v */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_144;
    case 'o': buffer_consume(b); goto st_160;
    default:
        goto name;
    }

st_144: /* va */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_145;
    case 'e': buffer_consume(b); goto st_148;
    case 'l': buffer_consume(b); goto st_151;
    case 's': buffer_consume(b); goto st_155;
    default:
        goto name;
    }

st_145: /* vaa */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_146;
    default:
        goto name;
    }

st_146: /* vaar */
    c = buffer_peek(b);
    switch(c){
    case 'g': buffer_consume(b); goto st_147;
    default:
        goto name;
    }

st_147: /* vaarg */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_VAARG;
    goto done;

st_148: /* vae */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_149;
    default:
        goto name;
    }

st_149: /* vaen */
    c = buffer_peek(b);
    switch(c){
    case 'd': buffer_consume(b); goto st_150;
    default:
        goto name;
    }

st_150: /* vaend */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_VAEND;
    goto done;

st_151: /* val */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_152;
    default:
        goto name;
    }

st_152: /* vali */
    c = buffer_peek(b);
    switch(c){
    case 's': buffer_consume(b); goto st_153;
    default:
        goto name;
    }

st_153: /* valis */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_154;
    default:
        goto name;
    }

st_154: /* valist */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_VALIST;
    goto done;

st_155: /* vas */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_156;
    default:
        goto name;
    }

st_156: /* vast */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_157;
    default:
        goto name;
    }

st_157: /* vasta */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_158;
    default:
        goto name;
    }

st_158: /* vastar */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_159;
    default:
        goto name;
    }

st_159: /* vastart */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_VASTART;
    goto done;

st_160: /* vo */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_161;
    default:
        goto name;
    }

st_161: /* voi */
    c = buffer_peek(b);
    switch(c){
    case 'd': buffer_consume(b); goto st_162;
    default:
        goto name;
    }

st_162: /* void */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_VOID;
    goto done;

st_163: /* y */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_164;
    default:
        goto name;
    }

st_164: /* yi */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_165;
    default:
        goto name;
    }

st_165: /* yie */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_166;
    default:
        goto name;
    }

st_166: /* yiel */
    c = buffer_peek(b);
    switch(c){
    case 'd': buffer_consume(b); goto st_167;
    default:
        goto name;
    }

st_167: /* yield */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_YIELD;
    goto done;

name:
    tk->tag = TK_NAME;
    
    while(1){
        c = buffer_peek(b);
        if( ('a'<=c && c<='z') || ('A'<=c && c<='Z') || c=='_' || ('0'<=c&&c<='9') ){
            buffer_consume(b);
        }else{
            goto done;
        }
    }
    goto done;
invalid:
    tk->tag = TK_ERROR;
    return false;
done:
    tk->len = b->pos - start;
    return true;
}
