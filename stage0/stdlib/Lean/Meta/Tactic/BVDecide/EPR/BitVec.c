// Lean compiler output
// Module: Lean.Meta.Tactic.BVDecide.EPR.BitVec
// Imports: public import Lean.Meta.Tactic.BVDecide.EPR.Basic public import Std.Tactic.BVDecide.Syntax import Std.Tactic.BVDecide.EPR.BitVec import Std.Tactic.BVDecide.Normalize.Prop import Lean.Meta.Sym.Simp.Rewrite import Lean.Meta.Sym.AbstractS import Lean.Meta.AppBuilder import Init.Data.Range.Polymorphic.Iterators
#include <lean/lean.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#elif defined(__GNUC__) && !defined(__CLANG__)
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#ifdef __cplusplus
extern "C" {
#endif
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
extern lean_object* l_Lean_instInhabitedExpr;
lean_object* l_BitVec_ofNat(lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr2(lean_object*, lean_object*);
lean_object* l_Lean_Expr_const___override(lean_object*, lean_object*);
lean_object* l_Lean_mkNatLit(lean_object*);
lean_object* l_Lean_mkAppB(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_array_get_borrowed(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkLt(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkDecideProof(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkEqRefl(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkAppM(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_mkConst(lean_object*, lean_object*);
lean_object* l_Lean_mkApp6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint64_t l_Lean_Expr_hash(lean_object*);
uint64_t lean_uint64_shift_right(uint64_t, uint64_t);
uint64_t lean_uint64_xor(uint64_t, uint64_t);
size_t lean_uint64_to_usize(uint64_t);
size_t lean_usize_of_nat(lean_object*);
size_t lean_usize_sub(size_t, size_t);
size_t lean_usize_land(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
uint8_t lean_expr_eqv(lean_object*, lean_object*);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lean_array_propagate_mark(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_array_fset(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Expr_app___override(lean_object*, lean_object*);
lean_object* l_Lean_Meta_Sym_shareCommonInc(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_mkApp8(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Level_ofNat(lean_object*);
lean_object* l_Lean_mkApp3(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_mkNot(lean_object*);
lean_object* l_Lean_mkArrow(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkLE(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
size_t lean_array_size(lean_object*);
uint64_t l_Lean_Meta_Tactic_BVDecide_EPR_instHashableSortId_hash(lean_object*);
lean_object* l_mkPanicMessageWithDecl(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
extern lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedBvSortInfo_default;
lean_object* lean_panic_fn_borrowed(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_to_list(lean_object*);
lean_object* lean_array_get(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_mkApp4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_mkApp5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
extern lean_object* l_Std_Tactic_BVDecide_EPR_BitVec_toBvPredPropDecls;
lean_object* lean_nat_sub(lean_object*, lean_object*);
extern lean_object* l_Std_Tactic_BVDecide_EPR_BitVec_toBvPredBoolDecls;
lean_object* l_Lean_stringToMessageData(lean_object*);
lean_object* lean_st_ref_get(lean_object*);
lean_object* l_Lean_Environment_setRecordingDeps(lean_object*, uint8_t);
extern lean_object* l_Std_Tactic_BVDecide_EPR_BitVec_maxToBvPredArity;
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_Lean_MessageData_ofFormat(lean_object*);
lean_object* l_Lean_MessageData_ofExpr(lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* l_instMonadEIO___redArg();
lean_object* l_StateRefT_x27_instMonad___redArg(lean_object*);
lean_object* l_Lean_Core_instMonadCoreM___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Core_instMonadCoreM___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_ReaderT_instFunctorOfMonad___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_ReaderT_instFunctorOfMonad___redArg___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_ReaderT_instApplicativeOfMonad___redArg___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_ReaderT_instApplicativeOfMonad___redArg___lam__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_ReaderT_instApplicativeOfMonad___redArg___lam__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_instMonadMetaM___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_instMonadMetaM___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_ReaderT_instMonad___redArg(lean_object*);
lean_object* l_instInhabitedOfMonad___redArg(lean_object*, lean_object*);
lean_object* l_Pi_instInhabited___redArg___lam__0(lean_object*, lean_object*);
lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDeclImp(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_BvSortInfo_mkMemProofOfGuard(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_log2(lean_object*);
lean_object* l_Lean_Meta_mkListLit(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_pow(lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkEq(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_forallTelescopeReducingAux(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Nat_nextPowerOfTwo(lean_object*);
lean_object* l_Lean_Name_mkStr5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_set(lean_object*, lean_object*, lean_object*);
lean_object* l_Array_toSubarray___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_obj_tag_nat(lean_object*);
lean_object* l_Lean_Meta_Sym_shareCommon(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
extern lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedQuantifiedFact_default;
lean_object* l_instInhabitedReaderT___redArg___lam__0___boxed(lean_object*, lean_object*);
lean_object* l_Lean_mkAppN(lean_object*, lean_object*);
uint8_t l_Lean_Expr_isFVar(lean_object*);
lean_object* l_Lean_Expr_sort___override(lean_object*);
lean_object* l_Lean_Expr_getAppNumArgs(lean_object*);
lean_object* l_Lean_Expr_fvarId_x21(lean_object*);
lean_object* l_Lean_FVarId_getType___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t l_Lean_Expr_isProp(lean_object*);
lean_object* l_Lean_Meta_instantiateMVarsIfMVarApp___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Expr_cleanupAnnotations(lean_object*);
uint8_t l_Lean_Expr_isApp(lean_object*);
lean_object* l_Lean_Expr_appFnCleanup___redArg(lean_object*);
uint8_t l_Lean_Expr_isConstOf(lean_object*, lean_object*);
lean_object* l_Lean_mkIff(lean_object*, lean_object*);
lean_object* lean_st_ref_take(lean_object*);
lean_object* l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
lean_object* lean_st_ref_put(lean_object*, lean_object*);
lean_object* l_Lean_Meta_Sym_Simp_simp___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_Sym_Simp_SimpM_run___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Meta_Sym_mkForallFVarsS(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkLambdaFVars(lean_object*, lean_object*, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_BvSortInfo_mkGuard(lean_object*, lean_object*);
lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withMVarContextImp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_st_mk_ref(lean_object*);
lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instHashableSortId_hash___boxed(lean_object*);
lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instDecidableEqSortId___boxed(lean_object*, lean_object*);
lean_object* l_instBEqOfDecidableEq___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*);
lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "_inhabitedExprDummy"};
static const lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__0 = (const lean_object*)&l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__0_value;
static const lean_ctor_object l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__0_value),LEAN_SCALAR_PTR_LITERAL(37, 247, 56, 151, 29, 116, 116, 243)}};
static const lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__1 = (const lean_object*)&l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__1_value;
static lean_once_cell_t l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__2;
static lean_once_cell_t l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__3;
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo;
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_panic___at___00Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0_spec__1(lean_object*);
static const lean_string_object l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 43, .m_capacity = 43, .m_length = 42, .m_data = "Std.Data.DHashMap.Internal.AssocList.Basic"};
static const lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__0 = (const lean_object*)&l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__0_value;
static const lean_string_object l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "Std.DHashMap.Internal.AssocList.get!"};
static const lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__1 = (const lean_object*)&l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__1_value;
static const lean_string_object l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 33, .m_capacity = 33, .m_length = 32, .m_data = "key is not present in hash table"};
static const lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__2 = (const lean_object*)&l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__2_value;
static lean_once_cell_t l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__3;
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___redArg(lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "Eq"};
static const lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__0 = (const lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__0_value;
static const lean_ctor_object l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__0_value),LEAN_SCALAR_PTR_LITERAL(143, 37, 101, 248, 9, 246, 191, 223)}};
static const lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__1 = (const lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__1_value;
static lean_once_cell_t l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__2;
static lean_once_cell_t l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__3;
static lean_once_cell_t l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4;
static const lean_string_object l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Bool"};
static const lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__5 = (const lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__5_value;
static const lean_ctor_object l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__5_value),LEAN_SCALAR_PTR_LITERAL(250, 44, 198, 216, 184, 195, 199, 178)}};
static const lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__6 = (const lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__6_value;
static lean_once_cell_t l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7;
static const lean_string_object l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "true"};
static const lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__8 = (const lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__8_value;
static const lean_ctor_object l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__9_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__5_value),LEAN_SCALAR_PTR_LITERAL(250, 44, 198, 216, 184, 195, 199, 178)}};
static const lean_ctor_object l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__9_value_aux_0),((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__8_value),LEAN_SCALAR_PTR_LITERAL(22, 245, 194, 28, 184, 9, 113, 128)}};
static const lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__9 = (const lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__9_value;
static lean_once_cell_t l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10;
LEAN_EXPORT lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__0;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Std"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Tactic"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "BVDecide"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "ofProp"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__4 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__4_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value),LEAN_SCALAR_PTR_LITERAL(48, 144, 193, 124, 159, 137, 91, 218)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_0),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value),LEAN_SCALAR_PTR_LITERAL(77, 161, 28, 104, 237, 118, 82, 71)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_2 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_1),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value),LEAN_SCALAR_PTR_LITERAL(160, 152, 89, 246, 197, 180, 246, 240)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_3 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_2),((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__5_value),LEAN_SCALAR_PTR_LITERAL(189, 0, 62, 153, 37, 253, 54, 88)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value_aux_3),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__4_value),LEAN_SCALAR_PTR_LITERAL(153, 71, 30, 209, 57, 12, 129, 48)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__6;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "eq_ofProp_eq_true"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__7 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__7_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value),LEAN_SCALAR_PTR_LITERAL(48, 144, 193, 124, 159, 137, 91, 218)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_0),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value),LEAN_SCALAR_PTR_LITERAL(77, 161, 28, 104, 237, 118, 82, 71)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_2 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_1),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value),LEAN_SCALAR_PTR_LITERAL(160, 152, 89, 246, 197, 180, 246, 240)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_3 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_2),((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__5_value),LEAN_SCALAR_PTR_LITERAL(189, 0, 62, 153, 37, 253, 54, 88)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value_aux_3),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__7_value),LEAN_SCALAR_PTR_LITERAL(156, 23, 81, 111, 11, 180, 107, 135)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__9;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "EPR"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "BitVec"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "toBvAux"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__12 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__12_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value),LEAN_SCALAR_PTR_LITERAL(48, 144, 193, 124, 159, 137, 91, 218)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_0),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value),LEAN_SCALAR_PTR_LITERAL(77, 161, 28, 104, 237, 118, 82, 71)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_2 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_1),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value),LEAN_SCALAR_PTR_LITERAL(160, 152, 89, 246, 197, 180, 246, 240)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_3 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_2),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10_value),LEAN_SCALAR_PTR_LITERAL(194, 239, 89, 128, 83, 215, 9, 208)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_4 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_3),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11_value),LEAN_SCALAR_PTR_LITERAL(169, 219, 99, 232, 185, 85, 134, 115)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value_aux_4),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__12_value),LEAN_SCALAR_PTR_LITERAL(169, 44, 27, 80, 162, 73, 229, 119)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11_value),LEAN_SCALAR_PTR_LITERAL(108, 178, 58, 132, 143, 189, 222, 74)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__14 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__14_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "eq_eq_toBvAux_eq_of_mem"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__16 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__16_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value),LEAN_SCALAR_PTR_LITERAL(48, 144, 193, 124, 159, 137, 91, 218)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_0),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value),LEAN_SCALAR_PTR_LITERAL(77, 161, 28, 104, 237, 118, 82, 71)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_2 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_1),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value),LEAN_SCALAR_PTR_LITERAL(160, 152, 89, 246, 197, 180, 246, 240)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_3 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_2),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10_value),LEAN_SCALAR_PTR_LITERAL(194, 239, 89, 128, 83, 215, 9, 208)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_4 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_3),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11_value),LEAN_SCALAR_PTR_LITERAL(169, 219, 99, 232, 185, 85, 134, 115)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value_aux_4),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__16_value),LEAN_SCALAR_PTR_LITERAL(157, 224, 42, 173, 68, 188, 168, 108)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "propext"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__18 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__18_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__18_value),LEAN_SCALAR_PTR_LITERAL(53, 150, 49, 30, 125, 3, 39, 172)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__19 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__19_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__20_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__20;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "eq_iff_iff"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__21 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__21_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__21_value),LEAN_SCALAR_PTR_LITERAL(31, 202, 150, 50, 184, 133, 187, 239)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__22 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__22_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__23_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__23;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0(lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__0;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Meta_Tactic_BVDecide_EPR_instHashableSortId_hash___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__0 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__0_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___redArg(lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0___closed__0 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0___closed__0_value;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0___boxed, .m_arity = 11, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__0 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__0_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(100000) << 1) | 1)),((lean_object*)(((size_t)(2) << 1) | 1))}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__1 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__1_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "mp"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__2 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__2_value;
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__3_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__0_value),LEAN_SCALAR_PTR_LITERAL(143, 37, 101, 248, 9, 246, 191, 223)}};
static const lean_ctor_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__3_value_aux_0),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__2_value),LEAN_SCALAR_PTR_LITERAL(183, 66, 254, 161, 210, 133, 94, 78)}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__3 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__3_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__4;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__5;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__6;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateGround(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateGround___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0;
static const lean_closure_object l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Core_instMonadCoreM___lam__0___boxed, .m_arity = 5, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__1 = (const lean_object*)&l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__1_value;
static const lean_closure_object l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Core_instMonadCoreM___lam__1___boxed, .m_arity = 7, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__2 = (const lean_object*)&l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__2_value;
static const lean_closure_object l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Meta_instMonadMetaM___lam__0___boxed, .m_arity = 7, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__3 = (const lean_object*)&l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__3_value;
static const lean_closure_object l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Meta_instMonadMetaM___lam__1___boxed, .m_arity = 9, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__4 = (const lean_object*)&l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__4_value;
LEAN_EXPORT lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg(lean_object*, lean_object*, lean_object*, uint8_t, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4_spec__8___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1___redArg(lean_object*);
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___redArg(lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___boxed(lean_object**);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__11(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__11___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg(lean_object*, uint8_t, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__1(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12___closed__0 = (const lean_object*)&l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12___closed__0_value;
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___redArg(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "Lean.Meta.Tactic.BVDecide.EPR.BitVec"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__0 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__0_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 98, .m_capacity = 98, .m_length = 97, .m_data = "_private.Lean.Meta.Tactic.BVDecide.EPR.BitVec.0.Lean.Meta.Tactic.BVDecide.EPR.translateQuantified"};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__1 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__1_value;
static const lean_string_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 59, .m_capacity = 59, .m_length = 58, .m_data = "assertion violation: args.size == hyp.boundSorts.size\n    "};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__2 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__2_value;
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__3;
static const lean_array_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__4 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__4_value;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4_spec__8(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_addMessageContextFull___at___00Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_addMessageContextFull___at___00Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___redArg(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__0 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__0_value;
static const lean_string_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 39, .m_capacity = 39, .m_length = 38, .m_data = "EPR predicates should not have arity 0"};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__1 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__1_value;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__2;
static const lean_string_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = "EPR predicates with more than "};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__3 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__3_value;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__4;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__5;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__6;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__7;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__8;
static const lean_string_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 35, .m_capacity = 35, .m_length = 34, .m_data = " arguments are not supported yet: "};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__9 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__9_value;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__10;
static lean_once_cell_t l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__11;
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__4(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__0(lean_object*, lean_object*);
static const lean_string_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "ofNat"};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1___closed__0 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1___closed__0_value;
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 25, .m_capacity = 25, .m_length = 24, .m_data = "toBvAux_ne_of_toBvAux_lt"};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__0 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__0_value;
static const lean_string_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = "toBvAux_le_ofNat_of_getElem_eq"};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__1 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__1_value;
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___boxed(lean_object**);
static const lean_closure_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__0, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__0 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__0_value;
static const lean_string_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "List"};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__1 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__1_value;
static const lean_string_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "eagerReduce"};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__2 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__2_value;
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__2_value),LEAN_SCALAR_PTR_LITERAL(238, 243, 67, 12, 220, 84, 120, 222)}};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__3 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__3_value;
static const lean_string_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "mem_of_getElem"};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__4 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__4_value;
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__5_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__1_value),LEAN_SCALAR_PTR_LITERAL(245, 188, 225, 225, 165, 5, 251, 132)}};
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__5_value_aux_0),((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__4_value),LEAN_SCALAR_PTR_LITERAL(82, 30, 238, 95, 18, 206, 11, 137)}};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__5 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__5_value;
static const lean_string_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = "toBvAux_lt_ofNat_length_of_mem"};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__6 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__6_value;
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value),LEAN_SCALAR_PTR_LITERAL(48, 144, 193, 124, 159, 137, 91, 218)}};
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_0),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value),LEAN_SCALAR_PTR_LITERAL(77, 161, 28, 104, 237, 118, 82, 71)}};
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_2 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_1),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value),LEAN_SCALAR_PTR_LITERAL(160, 152, 89, 246, 197, 180, 246, 240)}};
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_3 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_2),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10_value),LEAN_SCALAR_PTR_LITERAL(194, 239, 89, 128, 83, 215, 9, 208)}};
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_4 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_3),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11_value),LEAN_SCALAR_PTR_LITERAL(169, 219, 99, 232, 185, 85, 134, 115)}};
static const lean_ctor_object l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value_aux_4),((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__6_value),LEAN_SCALAR_PTR_LITERAL(57, 217, 250, 121, 113, 23, 57, 247)}};
static const lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7 = (const lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7_value;
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___boxed(lean_object**);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2_spec__7___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1___redArg(lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0___redArg(lean_object*, lean_object*, lean_object*);
static const lean_string_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "length"};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__0 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__0_value;
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__1_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__1_value),LEAN_SCALAR_PTR_LITERAL(245, 188, 225, 225, 165, 5, 251, 132)}};
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__1_value_aux_0),((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__0_value),LEAN_SCALAR_PTR_LITERAL(43, 95, 29, 103, 198, 8, 79, 225)}};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__1 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__1_value;
static const lean_string_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "toSortAux"};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__2 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__2_value;
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1_value),LEAN_SCALAR_PTR_LITERAL(48, 144, 193, 124, 159, 137, 91, 218)}};
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_0),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2_value),LEAN_SCALAR_PTR_LITERAL(77, 161, 28, 104, 237, 118, 82, 71)}};
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_2 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_1),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3_value),LEAN_SCALAR_PTR_LITERAL(160, 152, 89, 246, 197, 180, 246, 240)}};
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_3 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_2),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10_value),LEAN_SCALAR_PTR_LITERAL(194, 239, 89, 128, 83, 215, 9, 208)}};
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_4 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_3),((lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11_value),LEAN_SCALAR_PTR_LITERAL(169, 219, 99, 232, 185, 85, 134, 115)}};
static const lean_ctor_object l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value_aux_4),((lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__2_value),LEAN_SCALAR_PTR_LITERAL(75, 184, 98, 131, 154, 113, 52, 106)}};
static const lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3 = (const lean_object*)&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3_value;
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3(uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__4(uint8_t, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts___closed__0 = (const lean_object*)&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts___closed__0_value;
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___boxed(lean_object**);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___boxed(lean_object**);
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___boxed(lean_object**);
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2_spec__7(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__1(size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__0(size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__0(size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__0___boxed(lean_object**);
static const lean_ctor_object l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1___boxed__const__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + sizeof(size_t)*1, .m_other = 0, .m_tag = 0}, .m_objs = {(lean_object*)(size_t)(0ULL)}};
LEAN_EXPORT const lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1___boxed__const__1 = (const lean_object*)&l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1___boxed__const__1_value;
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_object* _init_l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__2(void){
_start:
{
lean_object* v___x_4_; lean_object* v___x_5_; lean_object* v___x_6_; 
v___x_4_ = lean_box(0);
v___x_5_ = ((lean_object*)(l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__1));
v___x_6_ = l_Lean_Expr_const___override(v___x_5_, v___x_4_);
return v___x_6_;
}
}
static lean_object* _init_l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__3(void){
_start:
{
lean_object* v___x_7_; lean_object* v___x_8_; lean_object* v___x_9_; 
v___x_7_ = lean_obj_once(&l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__2, &l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__2_once, _init_l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__2);
v___x_8_ = lean_unsigned_to_nat(0u);
v___x_9_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_9_, 0, v___x_8_);
lean_ctor_set(v___x_9_, 1, v___x_7_);
return v___x_9_;
}
}
static lean_object* _init_l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default(void){
_start:
{
lean_object* v___x_10_; 
v___x_10_ = lean_obj_once(&l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__3, &l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__3_once, _init_l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default___closed__3);
return v___x_10_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo(void){
_start:
{
lean_object* v___x_11_; 
v___x_11_ = l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default;
return v___x_11_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___redArg(lean_object* v_a_12_, lean_object* v_x_13_){
_start:
{
if (lean_obj_tag(v_x_13_) == 0)
{
lean_object* v___x_14_; 
v___x_14_ = lean_box(0);
return v___x_14_;
}
else
{
lean_object* v_key_15_; lean_object* v_value_16_; lean_object* v_tail_17_; uint8_t v___x_18_; 
v_key_15_ = lean_ctor_get(v_x_13_, 0);
v_value_16_ = lean_ctor_get(v_x_13_, 1);
v_tail_17_ = lean_ctor_get(v_x_13_, 2);
v___x_18_ = lean_expr_eqv(v_key_15_, v_a_12_);
if (v___x_18_ == 0)
{
v_x_13_ = v_tail_17_;
goto _start;
}
else
{
lean_object* v___x_20_; 
lean_inc(v_value_16_);
v___x_20_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_20_, 0, v_value_16_);
return v___x_20_;
}
}
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___redArg___boxed(lean_object* v_a_21_, lean_object* v_x_22_){
_start:
{
lean_object* v_res_23_; 
v_res_23_ = l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___redArg(v_a_21_, v_x_22_);
lean_dec(v_x_22_);
lean_dec_ref(v_a_21_);
return v_res_23_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(lean_object* v_m_24_, lean_object* v_a_25_){
_start:
{
lean_object* v_buckets_26_; lean_object* v___x_27_; uint64_t v___x_28_; uint64_t v___x_29_; uint64_t v___x_30_; uint64_t v_fold_31_; uint64_t v___x_32_; uint64_t v___x_33_; uint64_t v___x_34_; size_t v___x_35_; size_t v___x_36_; size_t v___x_37_; size_t v___x_38_; size_t v___x_39_; lean_object* v___x_40_; lean_object* v___x_41_; 
v_buckets_26_ = lean_ctor_get(v_m_24_, 1);
v___x_27_ = lean_array_get_size(v_buckets_26_);
v___x_28_ = l_Lean_Expr_hash(v_a_25_);
v___x_29_ = 32ULL;
v___x_30_ = lean_uint64_shift_right(v___x_28_, v___x_29_);
v_fold_31_ = lean_uint64_xor(v___x_28_, v___x_30_);
v___x_32_ = 16ULL;
v___x_33_ = lean_uint64_shift_right(v_fold_31_, v___x_32_);
v___x_34_ = lean_uint64_xor(v_fold_31_, v___x_33_);
v___x_35_ = lean_uint64_to_usize(v___x_34_);
v___x_36_ = lean_usize_of_nat(v___x_27_);
v___x_37_ = ((size_t)1ULL);
v___x_38_ = lean_usize_sub(v___x_36_, v___x_37_);
v___x_39_ = lean_usize_land(v___x_35_, v___x_38_);
v___x_40_ = lean_array_uget_borrowed(v_buckets_26_, v___x_39_);
v___x_41_ = l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___redArg(v_a_25_, v___x_40_);
return v___x_41_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg___boxed(lean_object* v_m_42_, lean_object* v_a_43_){
_start:
{
lean_object* v_res_44_; 
v_res_44_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_m_42_, v_a_43_);
lean_dec_ref(v_a_43_);
lean_dec_ref(v_m_42_);
return v_res_44_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f(lean_object* v_ctx_45_, lean_object* v_e_46_){
_start:
{
lean_object* v_sortMap_47_; lean_object* v_varMap_48_; lean_object* v___x_49_; 
v_sortMap_47_ = lean_ctor_get(v_ctx_45_, 2);
v_varMap_48_ = lean_ctor_get(v_ctx_45_, 3);
v___x_49_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_sortMap_47_, v_e_46_);
if (lean_obj_tag(v___x_49_) == 1)
{
return v___x_49_;
}
else
{
lean_object* v___x_50_; 
lean_dec(v___x_49_);
v___x_50_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_varMap_48_, v_e_46_);
if (lean_obj_tag(v___x_50_) == 0)
{
lean_object* v___x_51_; 
v___x_51_ = lean_box(0);
return v___x_51_;
}
else
{
lean_object* v_val_52_; lean_object* v___x_54_; uint8_t v_isShared_55_; uint8_t v_isSharedCheck_60_; 
v_val_52_ = lean_ctor_get(v___x_50_, 0);
v_isSharedCheck_60_ = !lean_is_exclusive(v___x_50_);
if (v_isSharedCheck_60_ == 0)
{
v___x_54_ = v___x_50_;
v_isShared_55_ = v_isSharedCheck_60_;
goto v_resetjp_53_;
}
else
{
lean_inc(v_val_52_);
lean_dec(v___x_50_);
v___x_54_ = lean_box(0);
v_isShared_55_ = v_isSharedCheck_60_;
goto v_resetjp_53_;
}
v_resetjp_53_:
{
lean_object* v_sort_56_; lean_object* v___x_58_; 
v_sort_56_ = lean_ctor_get(v_val_52_, 0);
lean_inc(v_sort_56_);
lean_dec(v_val_52_);
if (v_isShared_55_ == 0)
{
lean_ctor_set(v___x_54_, 0, v_sort_56_);
v___x_58_ = v___x_54_;
goto v_reusejp_57_;
}
else
{
lean_object* v_reuseFailAlloc_59_; 
v_reuseFailAlloc_59_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_59_, 0, v_sort_56_);
v___x_58_ = v_reuseFailAlloc_59_;
goto v_reusejp_57_;
}
v_reusejp_57_:
{
return v___x_58_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f___boxed(lean_object* v_ctx_61_, lean_object* v_e_62_){
_start:
{
lean_object* v_res_63_; 
v_res_63_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f(v_ctx_61_, v_e_62_);
lean_dec_ref(v_e_62_);
lean_dec_ref(v_ctx_61_);
return v_res_63_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0(lean_object* v_00_u03b2_64_, lean_object* v_m_65_, lean_object* v_a_66_){
_start:
{
lean_object* v___x_67_; 
v___x_67_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_m_65_, v_a_66_);
return v___x_67_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___boxed(lean_object* v_00_u03b2_68_, lean_object* v_m_69_, lean_object* v_a_70_){
_start:
{
lean_object* v_res_71_; 
v_res_71_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0(v_00_u03b2_68_, v_m_69_, v_a_70_);
lean_dec_ref(v_a_70_);
lean_dec_ref(v_m_69_);
return v_res_71_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0(lean_object* v_00_u03b2_72_, lean_object* v_a_73_, lean_object* v_x_74_){
_start:
{
lean_object* v___x_75_; 
v___x_75_ = l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___redArg(v_a_73_, v_x_74_);
return v___x_75_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0___boxed(lean_object* v_00_u03b2_76_, lean_object* v_a_77_, lean_object* v_x_78_){
_start:
{
lean_object* v_res_79_; 
v_res_79_ = l_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0_spec__0(v_00_u03b2_76_, v_a_77_, v_x_78_);
lean_dec(v_x_78_);
lean_dec_ref(v_a_77_);
return v_res_79_;
}
}
LEAN_EXPORT lean_object* l_panic___at___00Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0_spec__1(lean_object* v_msg_80_){
_start:
{
lean_object* v___x_81_; lean_object* v___x_82_; 
v___x_81_ = l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedBvSortInfo_default;
v___x_82_ = lean_panic_fn_borrowed(v___x_81_, v_msg_80_);
return v___x_82_;
}
}
static lean_object* _init_l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__3(void){
_start:
{
lean_object* v___x_86_; lean_object* v___x_87_; lean_object* v___x_88_; lean_object* v___x_89_; lean_object* v___x_90_; lean_object* v___x_91_; 
v___x_86_ = ((lean_object*)(l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__2));
v___x_87_ = lean_unsigned_to_nat(11u);
v___x_88_ = lean_unsigned_to_nat(163u);
v___x_89_ = ((lean_object*)(l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__1));
v___x_90_ = ((lean_object*)(l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__0));
v___x_91_ = l_mkPanicMessageWithDecl(v___x_90_, v___x_89_, v___x_88_, v___x_87_, v___x_86_);
return v___x_91_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0(lean_object* v_a_92_, lean_object* v_x_93_){
_start:
{
if (lean_obj_tag(v_x_93_) == 0)
{
lean_object* v___x_94_; lean_object* v___x_95_; 
v___x_94_ = lean_obj_once(&l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__3, &l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__3_once, _init_l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___closed__3);
v___x_95_ = l_panic___at___00Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0_spec__1(v___x_94_);
return v___x_95_;
}
else
{
lean_object* v_key_96_; lean_object* v_value_97_; lean_object* v_tail_98_; uint8_t v___x_99_; 
v_key_96_ = lean_ctor_get(v_x_93_, 0);
v_value_97_ = lean_ctor_get(v_x_93_, 1);
v_tail_98_ = lean_ctor_get(v_x_93_, 2);
v___x_99_ = lean_nat_dec_eq(v_key_96_, v_a_92_);
if (v___x_99_ == 0)
{
v_x_93_ = v_tail_98_;
goto _start;
}
else
{
lean_inc(v_value_97_);
return v_value_97_;
}
}
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0___boxed(lean_object* v_a_101_, lean_object* v_x_102_){
_start:
{
lean_object* v_res_103_; 
v_res_103_ = l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0(v_a_101_, v_x_102_);
lean_dec(v_x_102_);
lean_dec(v_a_101_);
return v_res_103_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(lean_object* v_m_104_, lean_object* v_a_105_){
_start:
{
lean_object* v_buckets_106_; lean_object* v___x_107_; uint64_t v___x_108_; uint64_t v___x_109_; uint64_t v___x_110_; uint64_t v_fold_111_; uint64_t v___x_112_; uint64_t v___x_113_; uint64_t v___x_114_; size_t v___x_115_; size_t v___x_116_; size_t v___x_117_; size_t v___x_118_; size_t v___x_119_; lean_object* v___x_120_; lean_object* v___x_121_; 
v_buckets_106_ = lean_ctor_get(v_m_104_, 1);
v___x_107_ = lean_array_get_size(v_buckets_106_);
v___x_108_ = l_Lean_Meta_Tactic_BVDecide_EPR_instHashableSortId_hash(v_a_105_);
v___x_109_ = 32ULL;
v___x_110_ = lean_uint64_shift_right(v___x_108_, v___x_109_);
v_fold_111_ = lean_uint64_xor(v___x_108_, v___x_110_);
v___x_112_ = 16ULL;
v___x_113_ = lean_uint64_shift_right(v_fold_111_, v___x_112_);
v___x_114_ = lean_uint64_xor(v_fold_111_, v___x_113_);
v___x_115_ = lean_uint64_to_usize(v___x_114_);
v___x_116_ = lean_usize_of_nat(v___x_107_);
v___x_117_ = ((size_t)1ULL);
v___x_118_ = lean_usize_sub(v___x_116_, v___x_117_);
v___x_119_ = lean_usize_land(v___x_115_, v___x_118_);
v___x_120_ = lean_array_uget_borrowed(v_buckets_106_, v___x_119_);
v___x_121_ = l_Std_DHashMap_Internal_AssocList_get_x21___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0_spec__0(v_a_105_, v___x_120_);
return v___x_121_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0___boxed(lean_object* v_m_122_, lean_object* v_a_123_){
_start:
{
lean_object* v_res_124_; 
v_res_124_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_m_122_, v_a_123_);
lean_dec(v_a_123_);
lean_dec_ref(v_m_122_);
return v_res_124_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f(lean_object* v_ctx_125_, lean_object* v_e_126_){
_start:
{
lean_object* v_sortInfo_127_; lean_object* v_sortMap_128_; lean_object* v_varMap_129_; lean_object* v___x_130_; 
v_sortInfo_127_ = lean_ctor_get(v_ctx_125_, 1);
v_sortMap_128_ = lean_ctor_get(v_ctx_125_, 2);
v_varMap_129_ = lean_ctor_get(v_ctx_125_, 3);
v___x_130_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_varMap_129_, v_e_126_);
if (lean_obj_tag(v___x_130_) == 1)
{
lean_object* v_val_131_; lean_object* v___x_133_; uint8_t v_isShared_134_; uint8_t v_isSharedCheck_139_; 
v_val_131_ = lean_ctor_get(v___x_130_, 0);
v_isSharedCheck_139_ = !lean_is_exclusive(v___x_130_);
if (v_isSharedCheck_139_ == 0)
{
v___x_133_ = v___x_130_;
v_isShared_134_ = v_isSharedCheck_139_;
goto v_resetjp_132_;
}
else
{
lean_inc(v_val_131_);
lean_dec(v___x_130_);
v___x_133_ = lean_box(0);
v_isShared_134_ = v_isSharedCheck_139_;
goto v_resetjp_132_;
}
v_resetjp_132_:
{
lean_object* v_memElemsProof_135_; lean_object* v___x_137_; 
v_memElemsProof_135_ = lean_ctor_get(v_val_131_, 1);
lean_inc_ref(v_memElemsProof_135_);
lean_dec(v_val_131_);
if (v_isShared_134_ == 0)
{
lean_ctor_set(v___x_133_, 0, v_memElemsProof_135_);
v___x_137_ = v___x_133_;
goto v_reusejp_136_;
}
else
{
lean_object* v_reuseFailAlloc_138_; 
v_reuseFailAlloc_138_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_138_, 0, v_memElemsProof_135_);
v___x_137_ = v_reuseFailAlloc_138_;
goto v_reusejp_136_;
}
v_reusejp_136_:
{
return v___x_137_;
}
}
}
else
{
lean_object* v___x_140_; 
lean_dec(v___x_130_);
v___x_140_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_sortMap_128_, v_e_126_);
if (lean_obj_tag(v___x_140_) == 1)
{
lean_object* v_val_141_; lean_object* v___x_142_; lean_object* v_elemListMemProofs_143_; lean_object* v___x_144_; 
v_val_141_ = lean_ctor_get(v___x_140_, 0);
lean_inc(v_val_141_);
lean_dec_ref_known(v___x_140_, 1);
v___x_142_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_sortInfo_127_, v_val_141_);
lean_dec(v_val_141_);
v_elemListMemProofs_143_ = lean_ctor_get(v___x_142_, 7);
lean_inc_ref(v_elemListMemProofs_143_);
lean_dec_ref(v___x_142_);
v___x_144_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_elemListMemProofs_143_, v_e_126_);
lean_dec_ref(v_elemListMemProofs_143_);
return v___x_144_;
}
else
{
lean_object* v___x_145_; 
lean_dec(v___x_140_);
v___x_145_ = lean_box(0);
return v___x_145_;
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f___boxed(lean_object* v_ctx_146_, lean_object* v_e_147_){
_start:
{
lean_object* v_res_148_; 
v_res_148_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f(v_ctx_146_, v_e_147_);
lean_dec_ref(v_e_147_);
lean_dec_ref(v_ctx_146_);
return v_res_148_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___redArg(lean_object* v_ctx_149_, uint8_t v___x_150_, lean_object* v_as_151_, size_t v_sz_152_, size_t v_i_153_, lean_object* v_b_154_){
_start:
{
uint8_t v___x_156_; 
v___x_156_ = lean_usize_dec_lt(v_i_153_, v_sz_152_);
if (v___x_156_ == 0)
{
lean_object* v___x_157_; 
v___x_157_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_157_, 0, v_b_154_);
return v___x_157_;
}
else
{
lean_object* v_snd_158_; lean_object* v___x_160_; uint8_t v_isShared_161_; uint8_t v_isSharedCheck_237_; 
v_snd_158_ = lean_ctor_get(v_b_154_, 1);
v_isSharedCheck_237_ = !lean_is_exclusive(v_b_154_);
if (v_isSharedCheck_237_ == 0)
{
lean_object* v_unused_238_; 
v_unused_238_ = lean_ctor_get(v_b_154_, 0);
lean_dec(v_unused_238_);
v___x_160_ = v_b_154_;
v_isShared_161_ = v_isSharedCheck_237_;
goto v_resetjp_159_;
}
else
{
lean_inc(v_snd_158_);
lean_dec(v_b_154_);
v___x_160_ = lean_box(0);
v_isShared_161_ = v_isSharedCheck_237_;
goto v_resetjp_159_;
}
v_resetjp_159_:
{
lean_object* v_snd_162_; lean_object* v_snd_163_; lean_object* v_fst_164_; lean_object* v___x_166_; uint8_t v_isShared_167_; uint8_t v_isSharedCheck_235_; 
v_snd_162_ = lean_ctor_get(v_snd_158_, 1);
lean_inc(v_snd_162_);
v_snd_163_ = lean_ctor_get(v_snd_162_, 1);
lean_inc(v_snd_163_);
v_fst_164_ = lean_ctor_get(v_snd_158_, 0);
v_isSharedCheck_235_ = !lean_is_exclusive(v_snd_158_);
if (v_isSharedCheck_235_ == 0)
{
lean_object* v_unused_236_; 
v_unused_236_ = lean_ctor_get(v_snd_158_, 1);
lean_dec(v_unused_236_);
v___x_166_ = v_snd_158_;
v_isShared_167_ = v_isSharedCheck_235_;
goto v_resetjp_165_;
}
else
{
lean_inc(v_fst_164_);
lean_dec(v_snd_158_);
v___x_166_ = lean_box(0);
v_isShared_167_ = v_isSharedCheck_235_;
goto v_resetjp_165_;
}
v_resetjp_165_:
{
lean_object* v_fst_168_; lean_object* v___x_170_; uint8_t v_isShared_171_; uint8_t v_isSharedCheck_233_; 
v_fst_168_ = lean_ctor_get(v_snd_162_, 0);
v_isSharedCheck_233_ = !lean_is_exclusive(v_snd_162_);
if (v_isSharedCheck_233_ == 0)
{
lean_object* v_unused_234_; 
v_unused_234_ = lean_ctor_get(v_snd_162_, 1);
lean_dec(v_unused_234_);
v___x_170_ = v_snd_162_;
v_isShared_171_ = v_isSharedCheck_233_;
goto v_resetjp_169_;
}
else
{
lean_inc(v_fst_168_);
lean_dec(v_snd_162_);
v___x_170_ = lean_box(0);
v_isShared_171_ = v_isSharedCheck_233_;
goto v_resetjp_169_;
}
v_resetjp_169_:
{
lean_object* v_array_172_; lean_object* v_start_173_; lean_object* v_stop_174_; lean_object* v___x_175_; uint8_t v___x_176_; 
v_array_172_ = lean_ctor_get(v_snd_163_, 0);
v_start_173_ = lean_ctor_get(v_snd_163_, 1);
v_stop_174_ = lean_ctor_get(v_snd_163_, 2);
v___x_175_ = lean_box(0);
v___x_176_ = lean_nat_dec_lt(v_start_173_, v_stop_174_);
if (v___x_176_ == 0)
{
lean_object* v___x_178_; 
if (v_isShared_171_ == 0)
{
v___x_178_ = v___x_170_;
goto v_reusejp_177_;
}
else
{
lean_object* v_reuseFailAlloc_186_; 
v_reuseFailAlloc_186_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_186_, 0, v_fst_168_);
lean_ctor_set(v_reuseFailAlloc_186_, 1, v_snd_163_);
v___x_178_ = v_reuseFailAlloc_186_;
goto v_reusejp_177_;
}
v_reusejp_177_:
{
lean_object* v___x_180_; 
if (v_isShared_167_ == 0)
{
lean_ctor_set(v___x_166_, 1, v___x_178_);
v___x_180_ = v___x_166_;
goto v_reusejp_179_;
}
else
{
lean_object* v_reuseFailAlloc_185_; 
v_reuseFailAlloc_185_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_185_, 0, v_fst_164_);
lean_ctor_set(v_reuseFailAlloc_185_, 1, v___x_178_);
v___x_180_ = v_reuseFailAlloc_185_;
goto v_reusejp_179_;
}
v_reusejp_179_:
{
lean_object* v___x_182_; 
if (v_isShared_161_ == 0)
{
lean_ctor_set(v___x_160_, 1, v___x_180_);
lean_ctor_set(v___x_160_, 0, v___x_175_);
v___x_182_ = v___x_160_;
goto v_reusejp_181_;
}
else
{
lean_object* v_reuseFailAlloc_184_; 
v_reuseFailAlloc_184_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_184_, 0, v___x_175_);
lean_ctor_set(v_reuseFailAlloc_184_, 1, v___x_180_);
v___x_182_ = v_reuseFailAlloc_184_;
goto v_reusejp_181_;
}
v_reusejp_181_:
{
lean_object* v___x_183_; 
v___x_183_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_183_, 0, v___x_182_);
return v___x_183_;
}
}
}
}
else
{
lean_object* v___x_188_; uint8_t v_isShared_189_; uint8_t v_isSharedCheck_229_; 
lean_inc(v_stop_174_);
lean_inc(v_start_173_);
lean_inc_ref(v_array_172_);
v_isSharedCheck_229_ = !lean_is_exclusive(v_snd_163_);
if (v_isSharedCheck_229_ == 0)
{
lean_object* v_unused_230_; lean_object* v_unused_231_; lean_object* v_unused_232_; 
v_unused_230_ = lean_ctor_get(v_snd_163_, 2);
lean_dec(v_unused_230_);
v_unused_231_ = lean_ctor_get(v_snd_163_, 1);
lean_dec(v_unused_231_);
v_unused_232_ = lean_ctor_get(v_snd_163_, 0);
lean_dec(v_unused_232_);
v___x_188_ = v_snd_163_;
v_isShared_189_ = v_isSharedCheck_229_;
goto v_resetjp_187_;
}
else
{
lean_dec(v_snd_163_);
v___x_188_ = lean_box(0);
v_isShared_189_ = v_isSharedCheck_229_;
goto v_resetjp_187_;
}
v_resetjp_187_:
{
lean_object* v_a_190_; lean_object* v___x_191_; lean_object* v___x_192_; lean_object* v___x_193_; lean_object* v___x_195_; 
v_a_190_ = lean_array_uget_borrowed(v_as_151_, v_i_153_);
v___x_191_ = lean_array_fget(v_array_172_, v_start_173_);
v___x_192_ = lean_unsigned_to_nat(1u);
v___x_193_ = lean_nat_add(v_start_173_, v___x_192_);
lean_dec(v_start_173_);
if (v_isShared_189_ == 0)
{
lean_ctor_set(v___x_188_, 1, v___x_193_);
v___x_195_ = v___x_188_;
goto v_reusejp_194_;
}
else
{
lean_object* v_reuseFailAlloc_228_; 
v_reuseFailAlloc_228_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_228_, 0, v_array_172_);
lean_ctor_set(v_reuseFailAlloc_228_, 1, v___x_193_);
lean_ctor_set(v_reuseFailAlloc_228_, 2, v_stop_174_);
v___x_195_ = v_reuseFailAlloc_228_;
goto v_reusejp_194_;
}
v_reusejp_194_:
{
lean_object* v___x_196_; 
v___x_196_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f(v_ctx_149_, v_a_190_);
if (lean_obj_tag(v___x_196_) == 1)
{
lean_object* v_val_197_; lean_object* v_sortInfo_198_; lean_object* v___x_199_; lean_object* v_toBv_200_; lean_object* v___x_201_; lean_object* v___x_202_; lean_object* v___x_203_; lean_object* v___x_205_; 
v_val_197_ = lean_ctor_get(v___x_196_, 0);
lean_inc(v_val_197_);
lean_dec_ref_known(v___x_196_, 1);
v_sortInfo_198_ = lean_ctor_get(v_ctx_149_, 1);
v___x_199_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_sortInfo_198_, v___x_191_);
lean_dec(v___x_191_);
v_toBv_200_ = lean_ctor_get(v___x_199_, 2);
lean_inc_ref(v_toBv_200_);
lean_dec_ref(v___x_199_);
lean_inc_n(v_a_190_, 2);
v___x_201_ = l_Lean_Expr_app___override(v_toBv_200_, v_a_190_);
v___x_202_ = l_Lean_Expr_app___override(v_fst_164_, v___x_201_);
v___x_203_ = l_Lean_mkAppB(v_fst_168_, v_a_190_, v_val_197_);
if (v_isShared_171_ == 0)
{
lean_ctor_set(v___x_170_, 1, v___x_195_);
lean_ctor_set(v___x_170_, 0, v___x_203_);
v___x_205_ = v___x_170_;
goto v_reusejp_204_;
}
else
{
lean_object* v_reuseFailAlloc_215_; 
v_reuseFailAlloc_215_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_215_, 0, v___x_203_);
lean_ctor_set(v_reuseFailAlloc_215_, 1, v___x_195_);
v___x_205_ = v_reuseFailAlloc_215_;
goto v_reusejp_204_;
}
v_reusejp_204_:
{
lean_object* v___x_207_; 
if (v_isShared_167_ == 0)
{
lean_ctor_set(v___x_166_, 1, v___x_205_);
lean_ctor_set(v___x_166_, 0, v___x_202_);
v___x_207_ = v___x_166_;
goto v_reusejp_206_;
}
else
{
lean_object* v_reuseFailAlloc_214_; 
v_reuseFailAlloc_214_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_214_, 0, v___x_202_);
lean_ctor_set(v_reuseFailAlloc_214_, 1, v___x_205_);
v___x_207_ = v_reuseFailAlloc_214_;
goto v_reusejp_206_;
}
v_reusejp_206_:
{
lean_object* v___x_209_; 
if (v_isShared_161_ == 0)
{
lean_ctor_set(v___x_160_, 1, v___x_207_);
lean_ctor_set(v___x_160_, 0, v___x_175_);
v___x_209_ = v___x_160_;
goto v_reusejp_208_;
}
else
{
lean_object* v_reuseFailAlloc_213_; 
v_reuseFailAlloc_213_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_213_, 0, v___x_175_);
lean_ctor_set(v_reuseFailAlloc_213_, 1, v___x_207_);
v___x_209_ = v_reuseFailAlloc_213_;
goto v_reusejp_208_;
}
v_reusejp_208_:
{
size_t v___x_210_; size_t v___x_211_; 
v___x_210_ = ((size_t)1ULL);
v___x_211_ = lean_usize_add(v_i_153_, v___x_210_);
v_i_153_ = v___x_211_;
v_b_154_ = v___x_209_;
goto _start;
}
}
}
}
else
{
lean_object* v___x_216_; lean_object* v___x_217_; lean_object* v___x_219_; 
lean_dec(v___x_196_);
lean_dec(v___x_191_);
v___x_216_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_216_, 0, v___x_150_);
lean_ctor_set_uint8(v___x_216_, 1, v___x_150_);
v___x_217_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_217_, 0, v___x_216_);
if (v_isShared_171_ == 0)
{
lean_ctor_set(v___x_170_, 1, v___x_195_);
v___x_219_ = v___x_170_;
goto v_reusejp_218_;
}
else
{
lean_object* v_reuseFailAlloc_227_; 
v_reuseFailAlloc_227_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_227_, 0, v_fst_168_);
lean_ctor_set(v_reuseFailAlloc_227_, 1, v___x_195_);
v___x_219_ = v_reuseFailAlloc_227_;
goto v_reusejp_218_;
}
v_reusejp_218_:
{
lean_object* v___x_221_; 
if (v_isShared_167_ == 0)
{
lean_ctor_set(v___x_166_, 1, v___x_219_);
v___x_221_ = v___x_166_;
goto v_reusejp_220_;
}
else
{
lean_object* v_reuseFailAlloc_226_; 
v_reuseFailAlloc_226_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_226_, 0, v_fst_164_);
lean_ctor_set(v_reuseFailAlloc_226_, 1, v___x_219_);
v___x_221_ = v_reuseFailAlloc_226_;
goto v_reusejp_220_;
}
v_reusejp_220_:
{
lean_object* v___x_223_; 
if (v_isShared_161_ == 0)
{
lean_ctor_set(v___x_160_, 1, v___x_221_);
lean_ctor_set(v___x_160_, 0, v___x_217_);
v___x_223_ = v___x_160_;
goto v_reusejp_222_;
}
else
{
lean_object* v_reuseFailAlloc_225_; 
v_reuseFailAlloc_225_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_225_, 0, v___x_217_);
lean_ctor_set(v_reuseFailAlloc_225_, 1, v___x_221_);
v___x_223_ = v_reuseFailAlloc_225_;
goto v_reusejp_222_;
}
v_reusejp_222_:
{
lean_object* v___x_224_; 
v___x_224_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_224_, 0, v___x_223_);
return v___x_224_;
}
}
}
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___redArg___boxed(lean_object* v_ctx_239_, lean_object* v___x_240_, lean_object* v_as_241_, lean_object* v_sz_242_, lean_object* v_i_243_, lean_object* v_b_244_, lean_object* v___y_245_){
_start:
{
uint8_t v___x_22261__boxed_246_; size_t v_sz_boxed_247_; size_t v_i_boxed_248_; lean_object* v_res_249_; 
v___x_22261__boxed_246_ = lean_unbox(v___x_240_);
v_sz_boxed_247_ = lean_unbox_usize(v_sz_242_);
lean_dec(v_sz_242_);
v_i_boxed_248_ = lean_unbox_usize(v_i_243_);
lean_dec(v_i_243_);
v_res_249_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___redArg(v_ctx_239_, v___x_22261__boxed_246_, v_as_241_, v_sz_boxed_247_, v_i_boxed_248_, v_b_244_);
lean_dec_ref(v_as_241_);
lean_dec_ref(v_ctx_239_);
return v_res_249_;
}
}
static lean_object* _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__2(void){
_start:
{
lean_object* v___x_253_; lean_object* v___x_254_; 
v___x_253_ = lean_unsigned_to_nat(1u);
v___x_254_ = l_Lean_Level_ofNat(v___x_253_);
return v___x_254_;
}
}
static lean_object* _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__3(void){
_start:
{
lean_object* v___x_255_; lean_object* v___x_256_; lean_object* v___x_257_; 
v___x_255_ = lean_box(0);
v___x_256_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__2, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__2_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__2);
v___x_257_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_257_, 0, v___x_256_);
lean_ctor_set(v___x_257_, 1, v___x_255_);
return v___x_257_;
}
}
static lean_object* _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4(void){
_start:
{
lean_object* v___x_258_; lean_object* v___x_259_; lean_object* v___x_260_; 
v___x_258_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__3, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__3_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__3);
v___x_259_ = ((lean_object*)(l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__1));
v___x_260_ = l_Lean_mkConst(v___x_259_, v___x_258_);
return v___x_260_;
}
}
static lean_object* _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7(void){
_start:
{
lean_object* v___x_264_; lean_object* v___x_265_; lean_object* v___x_266_; 
v___x_264_ = lean_box(0);
v___x_265_ = ((lean_object*)(l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__6));
v___x_266_ = l_Lean_mkConst(v___x_265_, v___x_264_);
return v___x_266_;
}
}
static lean_object* _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10(void){
_start:
{
lean_object* v___x_271_; lean_object* v___x_272_; lean_object* v___x_273_; 
v___x_271_ = lean_box(0);
v___x_272_ = ((lean_object*)(l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__9));
v___x_273_ = l_Lean_mkConst(v___x_272_, v___x_271_);
return v___x_273_;
}
}
LEAN_EXPORT lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1(lean_object* v_ctx_274_, uint8_t v___x_275_, lean_object* v_x_276_, lean_object* v_x_277_, lean_object* v_x_278_, lean_object* v___y_279_, lean_object* v___y_280_, lean_object* v___y_281_, lean_object* v___y_282_, lean_object* v___y_283_, lean_object* v___y_284_, lean_object* v___y_285_, lean_object* v___y_286_, lean_object* v___y_287_){
_start:
{
if (lean_obj_tag(v_x_276_) == 5)
{
lean_object* v_fn_289_; lean_object* v_arg_290_; lean_object* v___x_291_; lean_object* v___x_292_; lean_object* v___x_293_; 
v_fn_289_ = lean_ctor_get(v_x_276_, 0);
lean_inc_ref(v_fn_289_);
v_arg_290_ = lean_ctor_get(v_x_276_, 1);
lean_inc_ref(v_arg_290_);
lean_dec_ref_known(v_x_276_, 2);
v___x_291_ = lean_array_set(v_x_277_, v_x_278_, v_arg_290_);
v___x_292_ = lean_unsigned_to_nat(1u);
v___x_293_ = lean_nat_sub(v_x_278_, v___x_292_);
lean_dec(v_x_278_);
v_x_276_ = v_fn_289_;
v_x_277_ = v___x_291_;
v_x_278_ = v___x_293_;
goto _start;
}
else
{
lean_object* v_predInfo_295_; lean_object* v___x_296_; 
lean_dec(v_x_278_);
v_predInfo_295_ = lean_ctor_get(v_ctx_274_, 0);
v___x_296_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f_spec__0___redArg(v_predInfo_295_, v_x_276_);
lean_dec_ref(v_x_276_);
if (lean_obj_tag(v___x_296_) == 1)
{
lean_object* v_val_297_; lean_object* v___x_299_; uint8_t v_isShared_300_; uint8_t v_isSharedCheck_367_; 
v_val_297_ = lean_ctor_get(v___x_296_, 0);
v_isSharedCheck_367_ = !lean_is_exclusive(v___x_296_);
if (v_isSharedCheck_367_ == 0)
{
v___x_299_ = v___x_296_;
v_isShared_300_ = v_isSharedCheck_367_;
goto v_resetjp_298_;
}
else
{
lean_inc(v_val_297_);
lean_dec(v___x_296_);
v___x_299_ = lean_box(0);
v_isShared_300_ = v_isSharedCheck_367_;
goto v_resetjp_298_;
}
v_resetjp_298_:
{
lean_object* v_toPredInfo_301_; lean_object* v_bvPred_302_; lean_object* v_eqThm_303_; lean_object* v_argumentSorts_304_; uint8_t v_encoding_305_; lean_object* v___x_306_; lean_object* v___x_307_; uint8_t v___x_308_; 
v_toPredInfo_301_ = lean_ctor_get(v_val_297_, 0);
lean_inc_ref(v_toPredInfo_301_);
v_bvPred_302_ = lean_ctor_get(v_val_297_, 1);
lean_inc_ref(v_bvPred_302_);
v_eqThm_303_ = lean_ctor_get(v_val_297_, 2);
lean_inc_ref(v_eqThm_303_);
lean_dec(v_val_297_);
v_argumentSorts_304_ = lean_ctor_get(v_toPredInfo_301_, 0);
lean_inc_ref(v_argumentSorts_304_);
v_encoding_305_ = lean_ctor_get_uint8(v_toPredInfo_301_, sizeof(void*)*1);
lean_dec_ref(v_toPredInfo_301_);
v___x_306_ = lean_array_get_size(v_x_277_);
v___x_307_ = lean_array_get_size(v_argumentSorts_304_);
v___x_308_ = lean_nat_dec_eq(v___x_306_, v___x_307_);
if (v___x_308_ == 0)
{
lean_object* v___x_309_; lean_object* v___x_311_; 
lean_dec_ref(v_argumentSorts_304_);
lean_dec_ref(v_eqThm_303_);
lean_dec_ref(v_bvPred_302_);
lean_dec_ref(v_x_277_);
v___x_309_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_309_, 0, v___x_275_);
lean_ctor_set_uint8(v___x_309_, 1, v___x_275_);
if (v_isShared_300_ == 0)
{
lean_ctor_set_tag(v___x_299_, 0);
lean_ctor_set(v___x_299_, 0, v___x_309_);
v___x_311_ = v___x_299_;
goto v_reusejp_310_;
}
else
{
lean_object* v_reuseFailAlloc_312_; 
v_reuseFailAlloc_312_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_312_, 0, v___x_309_);
v___x_311_ = v_reuseFailAlloc_312_;
goto v_reusejp_310_;
}
v_reusejp_310_:
{
return v___x_311_;
}
}
else
{
lean_object* v___x_313_; lean_object* v___x_314_; lean_object* v___x_315_; lean_object* v___x_316_; lean_object* v___x_317_; lean_object* v___x_318_; size_t v_sz_319_; size_t v___x_320_; lean_object* v___x_321_; 
lean_del_object(v___x_299_);
v___x_313_ = lean_unsigned_to_nat(0u);
v___x_314_ = l_Array_toSubarray___redArg(v_argumentSorts_304_, v___x_313_, v___x_307_);
v___x_315_ = lean_box(0);
v___x_316_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_316_, 0, v_eqThm_303_);
lean_ctor_set(v___x_316_, 1, v___x_314_);
v___x_317_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_317_, 0, v_bvPred_302_);
lean_ctor_set(v___x_317_, 1, v___x_316_);
v___x_318_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_318_, 0, v___x_315_);
lean_ctor_set(v___x_318_, 1, v___x_317_);
v_sz_319_ = lean_array_size(v_x_277_);
v___x_320_ = ((size_t)0ULL);
v___x_321_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___redArg(v_ctx_274_, v___x_275_, v_x_277_, v_sz_319_, v___x_320_, v___x_318_);
lean_dec_ref(v_x_277_);
if (lean_obj_tag(v___x_321_) == 0)
{
lean_object* v_a_322_; lean_object* v___x_324_; uint8_t v_isShared_325_; uint8_t v_isSharedCheck_358_; 
v_a_322_ = lean_ctor_get(v___x_321_, 0);
v_isSharedCheck_358_ = !lean_is_exclusive(v___x_321_);
if (v_isSharedCheck_358_ == 0)
{
v___x_324_ = v___x_321_;
v_isShared_325_ = v_isSharedCheck_358_;
goto v_resetjp_323_;
}
else
{
lean_inc(v_a_322_);
lean_dec(v___x_321_);
v___x_324_ = lean_box(0);
v_isShared_325_ = v_isSharedCheck_358_;
goto v_resetjp_323_;
}
v_resetjp_323_:
{
lean_object* v_fst_326_; 
v_fst_326_ = lean_ctor_get(v_a_322_, 0);
if (lean_obj_tag(v_fst_326_) == 0)
{
lean_object* v_snd_327_; lean_object* v_snd_328_; lean_object* v_fst_329_; lean_object* v_fst_330_; lean_object* v_resExpr_332_; lean_object* v___x_337_; lean_object* v___x_338_; uint8_t v___x_339_; 
v_snd_327_ = lean_ctor_get(v_a_322_, 1);
lean_inc(v_snd_327_);
lean_dec(v_a_322_);
v_snd_328_ = lean_ctor_get(v_snd_327_, 1);
lean_inc(v_snd_328_);
v_fst_329_ = lean_ctor_get(v_snd_327_, 0);
lean_inc(v_fst_329_);
lean_dec(v_snd_327_);
v_fst_330_ = lean_ctor_get(v_snd_328_, 0);
lean_inc(v_fst_330_);
lean_dec(v_snd_328_);
v___x_337_ = lean_box(v_encoding_305_);
v___x_338_ = lean_obj_tag_nat(v___x_337_);
lean_dec(v___x_337_);
v___x_339_ = lean_nat_dec_eq(v___x_338_, v___x_313_);
if (v___x_339_ == 0)
{
v_resExpr_332_ = v_fst_329_;
goto v___jp_331_;
}
else
{
lean_object* v___x_340_; lean_object* v___x_341_; lean_object* v___x_342_; lean_object* v___x_343_; lean_object* v___x_344_; 
v___x_340_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4);
v___x_341_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7);
v___x_342_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10);
v___x_343_ = l_Lean_mkApp3(v___x_340_, v___x_341_, v_fst_329_, v___x_342_);
v___x_344_ = l_Lean_Meta_Sym_shareCommonInc(v___x_343_, v___y_282_, v___y_283_, v___y_284_, v___y_285_, v___y_286_, v___y_287_);
if (lean_obj_tag(v___x_344_) == 0)
{
lean_object* v_a_345_; 
v_a_345_ = lean_ctor_get(v___x_344_, 0);
lean_inc(v_a_345_);
lean_dec_ref_known(v___x_344_, 1);
v_resExpr_332_ = v_a_345_;
goto v___jp_331_;
}
else
{
lean_object* v_a_346_; lean_object* v___x_348_; uint8_t v_isShared_349_; uint8_t v_isSharedCheck_353_; 
lean_dec(v_fst_330_);
lean_del_object(v___x_324_);
v_a_346_ = lean_ctor_get(v___x_344_, 0);
v_isSharedCheck_353_ = !lean_is_exclusive(v___x_344_);
if (v_isSharedCheck_353_ == 0)
{
v___x_348_ = v___x_344_;
v_isShared_349_ = v_isSharedCheck_353_;
goto v_resetjp_347_;
}
else
{
lean_inc(v_a_346_);
lean_dec(v___x_344_);
v___x_348_ = lean_box(0);
v_isShared_349_ = v_isSharedCheck_353_;
goto v_resetjp_347_;
}
v_resetjp_347_:
{
lean_object* v___x_351_; 
if (v_isShared_349_ == 0)
{
v___x_351_ = v___x_348_;
goto v_reusejp_350_;
}
else
{
lean_object* v_reuseFailAlloc_352_; 
v_reuseFailAlloc_352_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_352_, 0, v_a_346_);
v___x_351_ = v_reuseFailAlloc_352_;
goto v_reusejp_350_;
}
v_reusejp_350_:
{
return v___x_351_;
}
}
}
}
v___jp_331_:
{
lean_object* v___x_333_; lean_object* v___x_335_; 
v___x_333_ = lean_alloc_ctor(1, 2, 2);
lean_ctor_set(v___x_333_, 0, v_resExpr_332_);
lean_ctor_set(v___x_333_, 1, v_fst_330_);
lean_ctor_set_uint8(v___x_333_, sizeof(void*)*2, v___x_308_);
lean_ctor_set_uint8(v___x_333_, sizeof(void*)*2 + 1, v___x_275_);
if (v_isShared_325_ == 0)
{
lean_ctor_set(v___x_324_, 0, v___x_333_);
v___x_335_ = v___x_324_;
goto v_reusejp_334_;
}
else
{
lean_object* v_reuseFailAlloc_336_; 
v_reuseFailAlloc_336_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_336_, 0, v___x_333_);
v___x_335_ = v_reuseFailAlloc_336_;
goto v_reusejp_334_;
}
v_reusejp_334_:
{
return v___x_335_;
}
}
}
else
{
lean_object* v_val_354_; lean_object* v___x_356_; 
lean_inc_ref(v_fst_326_);
lean_dec(v_a_322_);
v_val_354_ = lean_ctor_get(v_fst_326_, 0);
lean_inc(v_val_354_);
lean_dec_ref_known(v_fst_326_, 1);
if (v_isShared_325_ == 0)
{
lean_ctor_set(v___x_324_, 0, v_val_354_);
v___x_356_ = v___x_324_;
goto v_reusejp_355_;
}
else
{
lean_object* v_reuseFailAlloc_357_; 
v_reuseFailAlloc_357_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_357_, 0, v_val_354_);
v___x_356_ = v_reuseFailAlloc_357_;
goto v_reusejp_355_;
}
v_reusejp_355_:
{
return v___x_356_;
}
}
}
}
else
{
lean_object* v_a_359_; lean_object* v___x_361_; uint8_t v_isShared_362_; uint8_t v_isSharedCheck_366_; 
v_a_359_ = lean_ctor_get(v___x_321_, 0);
v_isSharedCheck_366_ = !lean_is_exclusive(v___x_321_);
if (v_isSharedCheck_366_ == 0)
{
v___x_361_ = v___x_321_;
v_isShared_362_ = v_isSharedCheck_366_;
goto v_resetjp_360_;
}
else
{
lean_inc(v_a_359_);
lean_dec(v___x_321_);
v___x_361_ = lean_box(0);
v_isShared_362_ = v_isSharedCheck_366_;
goto v_resetjp_360_;
}
v_resetjp_360_:
{
lean_object* v___x_364_; 
if (v_isShared_362_ == 0)
{
v___x_364_ = v___x_361_;
goto v_reusejp_363_;
}
else
{
lean_object* v_reuseFailAlloc_365_; 
v_reuseFailAlloc_365_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_365_, 0, v_a_359_);
v___x_364_ = v_reuseFailAlloc_365_;
goto v_reusejp_363_;
}
v_reusejp_363_:
{
return v___x_364_;
}
}
}
}
}
}
else
{
lean_object* v___x_368_; lean_object* v___x_369_; 
lean_dec(v___x_296_);
lean_dec_ref(v_x_277_);
v___x_368_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_368_, 0, v___x_275_);
lean_ctor_set_uint8(v___x_368_, 1, v___x_275_);
v___x_369_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_369_, 0, v___x_368_);
return v___x_369_;
}
}
}
}
LEAN_EXPORT lean_object* l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___boxed(lean_object* v_ctx_370_, lean_object* v___x_371_, lean_object* v_x_372_, lean_object* v_x_373_, lean_object* v_x_374_, lean_object* v___y_375_, lean_object* v___y_376_, lean_object* v___y_377_, lean_object* v___y_378_, lean_object* v___y_379_, lean_object* v___y_380_, lean_object* v___y_381_, lean_object* v___y_382_, lean_object* v___y_383_, lean_object* v___y_384_){
_start:
{
uint8_t v___x_22459__boxed_385_; lean_object* v_res_386_; 
v___x_22459__boxed_385_ = lean_unbox(v___x_371_);
v_res_386_ = l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1(v_ctx_370_, v___x_22459__boxed_385_, v_x_372_, v_x_373_, v_x_374_, v___y_375_, v___y_376_, v___y_377_, v___y_378_, v___y_379_, v___y_380_, v___y_381_, v___y_382_, v___y_383_);
lean_dec(v___y_383_);
lean_dec_ref(v___y_382_);
lean_dec(v___y_381_);
lean_dec_ref(v___y_380_);
lean_dec(v___y_379_);
lean_dec_ref(v___y_378_);
lean_dec(v___y_377_);
lean_dec_ref(v___y_376_);
lean_dec(v___y_375_);
lean_dec_ref(v_ctx_370_);
return v_res_386_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__0(void){
_start:
{
lean_object* v___x_387_; lean_object* v_dummy_388_; 
v___x_387_ = lean_box(0);
v_dummy_388_ = l_Lean_Expr_sort___override(v___x_387_);
return v_dummy_388_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__6(void){
_start:
{
lean_object* v___x_399_; lean_object* v___x_400_; lean_object* v___x_401_; 
v___x_399_ = lean_box(0);
v___x_400_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5));
v___x_401_ = l_Lean_mkConst(v___x_400_, v___x_399_);
return v___x_401_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__9(void){
_start:
{
lean_object* v___x_409_; lean_object* v___x_410_; lean_object* v___x_411_; 
v___x_409_ = lean_box(0);
v___x_410_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__8));
v___x_411_ = l_Lean_mkConst(v___x_410_, v___x_409_);
return v___x_411_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15(void){
_start:
{
lean_object* v___x_424_; lean_object* v___x_425_; lean_object* v___x_426_; 
v___x_424_ = lean_box(0);
v___x_425_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__14));
v___x_426_ = l_Lean_mkConst(v___x_425_, v___x_424_);
return v___x_426_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__20(void){
_start:
{
lean_object* v___x_438_; lean_object* v___x_439_; lean_object* v___x_440_; 
v___x_438_ = lean_box(0);
v___x_439_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__19));
v___x_440_ = l_Lean_mkConst(v___x_439_, v___x_438_);
return v___x_440_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__23(void){
_start:
{
lean_object* v___x_444_; lean_object* v___x_445_; lean_object* v___x_446_; 
v___x_444_ = lean_box(0);
v___x_445_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__22));
v___x_446_ = l_Lean_mkConst(v___x_445_, v___x_444_);
return v___x_446_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom(lean_object* v_ctx_447_, lean_object* v_e_448_, lean_object* v_a_449_, lean_object* v_a_450_, lean_object* v_a_451_, lean_object* v_a_452_, lean_object* v_a_453_, lean_object* v_a_454_, lean_object* v_a_455_, lean_object* v_a_456_, lean_object* v_a_457_){
_start:
{
lean_object* v___y_460_; lean_object* v___y_461_; lean_object* v___y_462_; lean_object* v___y_463_; lean_object* v___y_464_; lean_object* v___y_465_; lean_object* v___y_466_; lean_object* v___y_467_; lean_object* v___y_468_; lean_object* v___x_523_; 
lean_inc_ref(v_e_448_);
v___x_523_ = l_Lean_Meta_instantiateMVarsIfMVarApp___redArg(v_e_448_, v_a_455_);
if (lean_obj_tag(v___x_523_) == 0)
{
lean_object* v_a_524_; lean_object* v___x_526_; uint8_t v_isShared_527_; uint8_t v_isSharedCheck_637_; 
v_a_524_ = lean_ctor_get(v___x_523_, 0);
v_isSharedCheck_637_ = !lean_is_exclusive(v___x_523_);
if (v_isSharedCheck_637_ == 0)
{
v___x_526_ = v___x_523_;
v_isShared_527_ = v_isSharedCheck_637_;
goto v_resetjp_525_;
}
else
{
lean_inc(v_a_524_);
lean_dec(v___x_523_);
v___x_526_ = lean_box(0);
v_isShared_527_ = v_isSharedCheck_637_;
goto v_resetjp_525_;
}
v_resetjp_525_:
{
lean_object* v___x_528_; uint8_t v___x_529_; 
v___x_528_ = l_Lean_Expr_cleanupAnnotations(v_a_524_);
lean_dec(v_a_524_);
v___x_529_ = l_Lean_Expr_isApp(v___x_528_);
if (v___x_529_ == 0)
{
lean_dec_ref(v___x_528_);
lean_del_object(v___x_526_);
v___y_460_ = v_a_449_;
v___y_461_ = v_a_450_;
v___y_462_ = v_a_451_;
v___y_463_ = v_a_452_;
v___y_464_ = v_a_453_;
v___y_465_ = v_a_454_;
v___y_466_ = v_a_455_;
v___y_467_ = v_a_456_;
v___y_468_ = v_a_457_;
goto v___jp_459_;
}
else
{
lean_object* v___x_530_; lean_object* v___x_531_; uint8_t v___x_532_; 
v___x_530_ = l_Lean_Expr_appFnCleanup___redArg(v___x_528_);
v___x_531_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__5));
v___x_532_ = l_Lean_Expr_isConstOf(v___x_530_, v___x_531_);
if (v___x_532_ == 0)
{
uint8_t v___x_533_; 
v___x_533_ = l_Lean_Expr_isApp(v___x_530_);
if (v___x_533_ == 0)
{
lean_dec_ref(v___x_530_);
lean_dec_ref(v___x_528_);
lean_del_object(v___x_526_);
v___y_460_ = v_a_449_;
v___y_461_ = v_a_450_;
v___y_462_ = v_a_451_;
v___y_463_ = v_a_452_;
v___y_464_ = v_a_453_;
v___y_465_ = v_a_454_;
v___y_466_ = v_a_455_;
v___y_467_ = v_a_456_;
v___y_468_ = v_a_457_;
goto v___jp_459_;
}
else
{
lean_object* v___x_534_; uint8_t v___x_535_; 
v___x_534_ = l_Lean_Expr_appFnCleanup___redArg(v___x_530_);
v___x_535_ = l_Lean_Expr_isApp(v___x_534_);
if (v___x_535_ == 0)
{
lean_dec_ref(v___x_534_);
lean_dec_ref(v___x_530_);
lean_dec_ref(v___x_528_);
lean_del_object(v___x_526_);
v___y_460_ = v_a_449_;
v___y_461_ = v_a_450_;
v___y_462_ = v_a_451_;
v___y_463_ = v_a_452_;
v___y_464_ = v_a_453_;
v___y_465_ = v_a_454_;
v___y_466_ = v_a_455_;
v___y_467_ = v_a_456_;
v___y_468_ = v_a_457_;
goto v___jp_459_;
}
else
{
lean_object* v___x_536_; lean_object* v___x_537_; uint8_t v___x_538_; 
v___x_536_ = l_Lean_Expr_appFnCleanup___redArg(v___x_534_);
v___x_537_ = ((lean_object*)(l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__1));
v___x_538_ = l_Lean_Expr_isConstOf(v___x_536_, v___x_537_);
if (v___x_538_ == 0)
{
uint8_t v___x_539_; 
lean_dec_ref(v___x_534_);
lean_dec_ref(v___x_530_);
lean_dec_ref(v___x_528_);
v___x_539_ = l_Lean_Expr_isApp(v___x_536_);
if (v___x_539_ == 0)
{
lean_dec_ref(v___x_536_);
lean_del_object(v___x_526_);
v___y_460_ = v_a_449_;
v___y_461_ = v_a_450_;
v___y_462_ = v_a_451_;
v___y_463_ = v_a_452_;
v___y_464_ = v_a_453_;
v___y_465_ = v_a_454_;
v___y_466_ = v_a_455_;
v___y_467_ = v_a_456_;
v___y_468_ = v_a_457_;
goto v___jp_459_;
}
else
{
lean_object* v___x_540_; uint8_t v___x_541_; 
v___x_540_ = l_Lean_Expr_appFnCleanup___redArg(v___x_536_);
lean_dec_ref(v___x_536_);
v___x_541_ = l_Lean_Expr_isApp(v___x_540_);
if (v___x_541_ == 0)
{
lean_dec_ref(v___x_540_);
lean_del_object(v___x_526_);
v___y_460_ = v_a_449_;
v___y_461_ = v_a_450_;
v___y_462_ = v_a_451_;
v___y_463_ = v_a_452_;
v___y_464_ = v_a_453_;
v___y_465_ = v_a_454_;
v___y_466_ = v_a_455_;
v___y_467_ = v_a_456_;
v___y_468_ = v_a_457_;
goto v___jp_459_;
}
else
{
lean_object* v___x_542_; lean_object* v___x_543_; uint8_t v___x_544_; 
v___x_542_ = l_Lean_Expr_appFnCleanup___redArg(v___x_540_);
lean_dec_ref(v___x_540_);
v___x_543_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13));
v___x_544_ = l_Lean_Expr_isConstOf(v___x_542_, v___x_543_);
lean_dec_ref(v___x_542_);
if (v___x_544_ == 0)
{
lean_del_object(v___x_526_);
v___y_460_ = v_a_449_;
v___y_461_ = v_a_450_;
v___y_462_ = v_a_451_;
v___y_463_ = v_a_452_;
v___y_464_ = v_a_453_;
v___y_465_ = v_a_454_;
v___y_466_ = v_a_455_;
v___y_467_ = v_a_456_;
v___y_468_ = v_a_457_;
goto v___jp_459_;
}
else
{
lean_object* v___x_545_; lean_object* v___x_547_; 
lean_dec_ref(v_e_448_);
v___x_545_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_545_, 0, v___x_544_);
lean_ctor_set_uint8(v___x_545_, 1, v___x_538_);
if (v_isShared_527_ == 0)
{
lean_ctor_set(v___x_526_, 0, v___x_545_);
v___x_547_ = v___x_526_;
goto v_reusejp_546_;
}
else
{
lean_object* v_reuseFailAlloc_548_; 
v_reuseFailAlloc_548_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_548_, 0, v___x_545_);
v___x_547_ = v_reuseFailAlloc_548_;
goto v_reusejp_546_;
}
v_reusejp_546_:
{
return v___x_547_;
}
}
}
}
}
else
{
lean_object* v_arg_549_; lean_object* v_arg_550_; lean_object* v_arg_551_; uint8_t v___x_552_; 
lean_dec_ref(v___x_536_);
v_arg_549_ = lean_ctor_get(v___x_528_, 1);
lean_inc_ref(v_arg_549_);
lean_dec_ref(v___x_528_);
v_arg_550_ = lean_ctor_get(v___x_530_, 1);
lean_inc_ref(v_arg_550_);
lean_dec_ref(v___x_530_);
v_arg_551_ = lean_ctor_get(v___x_534_, 1);
lean_inc_ref(v_arg_551_);
lean_dec_ref(v___x_534_);
v___x_552_ = l_Lean_Expr_isProp(v_arg_551_);
if (v___x_552_ == 0)
{
lean_object* v___x_553_; 
lean_dec_ref(v_e_448_);
v___x_553_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getSort_x3f(v_ctx_447_, v_arg_550_);
if (lean_obj_tag(v___x_553_) == 1)
{
lean_object* v_val_554_; lean_object* v___x_555_; 
v_val_554_ = lean_ctor_get(v___x_553_, 0);
lean_inc(v_val_554_);
lean_dec_ref_known(v___x_553_, 1);
v___x_555_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f(v_ctx_447_, v_arg_550_);
if (lean_obj_tag(v___x_555_) == 1)
{
lean_object* v_val_556_; lean_object* v___x_557_; 
v_val_556_ = lean_ctor_get(v___x_555_, 0);
lean_inc(v_val_556_);
lean_dec_ref_known(v___x_555_, 1);
v___x_557_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f(v_ctx_447_, v_arg_549_);
if (lean_obj_tag(v___x_557_) == 1)
{
lean_object* v_val_558_; lean_object* v_sortInfo_559_; lean_object* v___x_560_; lean_object* v_toSortInfo_561_; lean_object* v_width_562_; lean_object* v_toBv_563_; lean_object* v_elemList_564_; lean_object* v_elemListLt_565_; lean_object* v___x_566_; lean_object* v___x_567_; lean_object* v___x_568_; lean_object* v___x_569_; lean_object* v___x_570_; lean_object* v___x_571_; lean_object* v___x_572_; lean_object* v___x_573_; lean_object* v___x_574_; 
lean_del_object(v___x_526_);
v_val_558_ = lean_ctor_get(v___x_557_, 0);
lean_inc(v_val_558_);
lean_dec_ref_known(v___x_557_, 1);
v_sortInfo_559_ = lean_ctor_get(v_ctx_447_, 1);
v___x_560_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_sortInfo_559_, v_val_554_);
lean_dec(v_val_554_);
v_toSortInfo_561_ = lean_ctor_get(v___x_560_, 0);
lean_inc_ref(v_toSortInfo_561_);
v_width_562_ = lean_ctor_get(v___x_560_, 1);
lean_inc(v_width_562_);
v_toBv_563_ = lean_ctor_get(v___x_560_, 2);
lean_inc_ref_n(v_toBv_563_, 2);
v_elemList_564_ = lean_ctor_get(v___x_560_, 4);
lean_inc_ref(v_elemList_564_);
v_elemListLt_565_ = lean_ctor_get(v___x_560_, 5);
lean_inc_ref(v_elemListLt_565_);
lean_dec_ref(v___x_560_);
v___x_566_ = lean_box(0);
v___x_567_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4);
v___x_568_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15);
v___x_569_ = l_Lean_mkNatLit(v_width_562_);
lean_inc_ref(v___x_569_);
v___x_570_ = l_Lean_Expr_app___override(v___x_568_, v___x_569_);
lean_inc_ref(v_arg_550_);
v___x_571_ = l_Lean_Expr_app___override(v_toBv_563_, v_arg_550_);
lean_inc_ref(v_arg_549_);
v___x_572_ = l_Lean_Expr_app___override(v_toBv_563_, v_arg_549_);
v___x_573_ = l_Lean_mkApp3(v___x_567_, v___x_570_, v___x_571_, v___x_572_);
v___x_574_ = l_Lean_Meta_Sym_shareCommonInc(v___x_573_, v_a_452_, v_a_453_, v_a_454_, v_a_455_, v_a_456_, v_a_457_);
if (lean_obj_tag(v___x_574_) == 0)
{
lean_object* v_a_575_; lean_object* v___x_577_; uint8_t v_isShared_578_; uint8_t v_isSharedCheck_588_; 
v_a_575_ = lean_ctor_get(v___x_574_, 0);
v_isSharedCheck_588_ = !lean_is_exclusive(v___x_574_);
if (v_isSharedCheck_588_ == 0)
{
v___x_577_ = v___x_574_;
v_isShared_578_ = v_isSharedCheck_588_;
goto v_resetjp_576_;
}
else
{
lean_inc(v_a_575_);
lean_dec(v___x_574_);
v___x_577_ = lean_box(0);
v_isShared_578_ = v_isSharedCheck_588_;
goto v_resetjp_576_;
}
v_resetjp_576_:
{
lean_object* v_level_579_; lean_object* v___x_580_; lean_object* v___x_581_; lean_object* v___x_582_; lean_object* v___x_583_; lean_object* v___x_584_; lean_object* v___x_586_; 
v_level_579_ = lean_ctor_get(v_toSortInfo_561_, 1);
lean_inc(v_level_579_);
lean_dec_ref(v_toSortInfo_561_);
v___x_580_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__17));
v___x_581_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_581_, 0, v_level_579_);
lean_ctor_set(v___x_581_, 1, v___x_566_);
v___x_582_ = l_Lean_mkConst(v___x_580_, v___x_581_);
v___x_583_ = l_Lean_mkApp8(v___x_582_, v_arg_551_, v___x_569_, v_elemList_564_, v_elemListLt_565_, v_arg_550_, v_arg_549_, v_val_556_, v_val_558_);
v___x_584_ = lean_alloc_ctor(1, 2, 2);
lean_ctor_set(v___x_584_, 0, v_a_575_);
lean_ctor_set(v___x_584_, 1, v___x_583_);
lean_ctor_set_uint8(v___x_584_, sizeof(void*)*2, v___x_538_);
lean_ctor_set_uint8(v___x_584_, sizeof(void*)*2 + 1, v___x_552_);
if (v_isShared_578_ == 0)
{
lean_ctor_set(v___x_577_, 0, v___x_584_);
v___x_586_ = v___x_577_;
goto v_reusejp_585_;
}
else
{
lean_object* v_reuseFailAlloc_587_; 
v_reuseFailAlloc_587_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_587_, 0, v___x_584_);
v___x_586_ = v_reuseFailAlloc_587_;
goto v_reusejp_585_;
}
v_reusejp_585_:
{
return v___x_586_;
}
}
}
else
{
lean_object* v_a_589_; lean_object* v___x_591_; uint8_t v_isShared_592_; uint8_t v_isSharedCheck_596_; 
lean_dec_ref(v___x_569_);
lean_dec_ref(v_elemListLt_565_);
lean_dec_ref(v_elemList_564_);
lean_dec_ref(v_toSortInfo_561_);
lean_dec(v_val_558_);
lean_dec(v_val_556_);
lean_dec_ref(v_arg_551_);
lean_dec_ref(v_arg_550_);
lean_dec_ref(v_arg_549_);
v_a_589_ = lean_ctor_get(v___x_574_, 0);
v_isSharedCheck_596_ = !lean_is_exclusive(v___x_574_);
if (v_isSharedCheck_596_ == 0)
{
v___x_591_ = v___x_574_;
v_isShared_592_ = v_isSharedCheck_596_;
goto v_resetjp_590_;
}
else
{
lean_inc(v_a_589_);
lean_dec(v___x_574_);
v___x_591_ = lean_box(0);
v_isShared_592_ = v_isSharedCheck_596_;
goto v_resetjp_590_;
}
v_resetjp_590_:
{
lean_object* v___x_594_; 
if (v_isShared_592_ == 0)
{
v___x_594_ = v___x_591_;
goto v_reusejp_593_;
}
else
{
lean_object* v_reuseFailAlloc_595_; 
v_reuseFailAlloc_595_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_595_, 0, v_a_589_);
v___x_594_ = v_reuseFailAlloc_595_;
goto v_reusejp_593_;
}
v_reusejp_593_:
{
return v___x_594_;
}
}
}
}
else
{
lean_object* v___x_597_; lean_object* v___x_599_; 
lean_dec(v___x_557_);
lean_dec(v_val_556_);
lean_dec(v_val_554_);
lean_dec_ref(v_arg_551_);
lean_dec_ref(v_arg_550_);
lean_dec_ref(v_arg_549_);
v___x_597_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_597_, 0, v___x_552_);
lean_ctor_set_uint8(v___x_597_, 1, v___x_552_);
if (v_isShared_527_ == 0)
{
lean_ctor_set(v___x_526_, 0, v___x_597_);
v___x_599_ = v___x_526_;
goto v_reusejp_598_;
}
else
{
lean_object* v_reuseFailAlloc_600_; 
v_reuseFailAlloc_600_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_600_, 0, v___x_597_);
v___x_599_ = v_reuseFailAlloc_600_;
goto v_reusejp_598_;
}
v_reusejp_598_:
{
return v___x_599_;
}
}
}
else
{
lean_object* v___x_601_; lean_object* v___x_603_; 
lean_dec(v___x_555_);
lean_dec(v_val_554_);
lean_dec_ref(v_arg_551_);
lean_dec_ref(v_arg_550_);
lean_dec_ref(v_arg_549_);
v___x_601_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_601_, 0, v___x_552_);
lean_ctor_set_uint8(v___x_601_, 1, v___x_552_);
if (v_isShared_527_ == 0)
{
lean_ctor_set(v___x_526_, 0, v___x_601_);
v___x_603_ = v___x_526_;
goto v_reusejp_602_;
}
else
{
lean_object* v_reuseFailAlloc_604_; 
v_reuseFailAlloc_604_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_604_, 0, v___x_601_);
v___x_603_ = v_reuseFailAlloc_604_;
goto v_reusejp_602_;
}
v_reusejp_602_:
{
return v___x_603_;
}
}
}
else
{
lean_object* v___x_605_; lean_object* v___x_607_; 
lean_dec(v___x_553_);
lean_dec_ref(v_arg_551_);
lean_dec_ref(v_arg_550_);
lean_dec_ref(v_arg_549_);
v___x_605_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_605_, 0, v___x_552_);
lean_ctor_set_uint8(v___x_605_, 1, v___x_552_);
if (v_isShared_527_ == 0)
{
lean_ctor_set(v___x_526_, 0, v___x_605_);
v___x_607_ = v___x_526_;
goto v_reusejp_606_;
}
else
{
lean_object* v_reuseFailAlloc_608_; 
v_reuseFailAlloc_608_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_608_, 0, v___x_605_);
v___x_607_ = v_reuseFailAlloc_608_;
goto v_reusejp_606_;
}
v_reusejp_606_:
{
return v___x_607_;
}
}
}
else
{
lean_object* v___x_609_; lean_object* v___x_610_; 
lean_dec_ref(v_arg_551_);
lean_del_object(v___x_526_);
lean_inc_ref(v_arg_549_);
lean_inc_ref(v_arg_550_);
v___x_609_ = l_Lean_mkIff(v_arg_550_, v_arg_549_);
v___x_610_ = l_Lean_Meta_Sym_shareCommonInc(v___x_609_, v_a_452_, v_a_453_, v_a_454_, v_a_455_, v_a_456_, v_a_457_);
if (lean_obj_tag(v___x_610_) == 0)
{
lean_object* v_a_611_; lean_object* v___x_613_; uint8_t v_isShared_614_; uint8_t v_isSharedCheck_623_; 
v_a_611_ = lean_ctor_get(v___x_610_, 0);
v_isSharedCheck_623_ = !lean_is_exclusive(v___x_610_);
if (v_isSharedCheck_623_ == 0)
{
v___x_613_ = v___x_610_;
v_isShared_614_ = v_isSharedCheck_623_;
goto v_resetjp_612_;
}
else
{
lean_inc(v_a_611_);
lean_dec(v___x_610_);
v___x_613_ = lean_box(0);
v_isShared_614_ = v_isSharedCheck_623_;
goto v_resetjp_612_;
}
v_resetjp_612_:
{
lean_object* v___x_615_; lean_object* v___x_616_; lean_object* v___x_617_; lean_object* v___x_618_; lean_object* v___x_619_; lean_object* v___x_621_; 
v___x_615_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__20, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__20_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__20);
v___x_616_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__23, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__23_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__23);
v___x_617_ = l_Lean_mkAppB(v___x_616_, v_arg_550_, v_arg_549_);
lean_inc(v_a_611_);
v___x_618_ = l_Lean_mkApp3(v___x_615_, v_e_448_, v_a_611_, v___x_617_);
v___x_619_ = lean_alloc_ctor(1, 2, 2);
lean_ctor_set(v___x_619_, 0, v_a_611_);
lean_ctor_set(v___x_619_, 1, v___x_618_);
lean_ctor_set_uint8(v___x_619_, sizeof(void*)*2, v___x_532_);
lean_ctor_set_uint8(v___x_619_, sizeof(void*)*2 + 1, v___x_532_);
if (v_isShared_614_ == 0)
{
lean_ctor_set(v___x_613_, 0, v___x_619_);
v___x_621_ = v___x_613_;
goto v_reusejp_620_;
}
else
{
lean_object* v_reuseFailAlloc_622_; 
v_reuseFailAlloc_622_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_622_, 0, v___x_619_);
v___x_621_ = v_reuseFailAlloc_622_;
goto v_reusejp_620_;
}
v_reusejp_620_:
{
return v___x_621_;
}
}
}
else
{
lean_object* v_a_624_; lean_object* v___x_626_; uint8_t v_isShared_627_; uint8_t v_isSharedCheck_631_; 
lean_dec_ref(v_arg_550_);
lean_dec_ref(v_arg_549_);
lean_dec_ref(v_e_448_);
v_a_624_ = lean_ctor_get(v___x_610_, 0);
v_isSharedCheck_631_ = !lean_is_exclusive(v___x_610_);
if (v_isSharedCheck_631_ == 0)
{
v___x_626_ = v___x_610_;
v_isShared_627_ = v_isSharedCheck_631_;
goto v_resetjp_625_;
}
else
{
lean_inc(v_a_624_);
lean_dec(v___x_610_);
v___x_626_ = lean_box(0);
v_isShared_627_ = v_isSharedCheck_631_;
goto v_resetjp_625_;
}
v_resetjp_625_:
{
lean_object* v___x_629_; 
if (v_isShared_627_ == 0)
{
v___x_629_ = v___x_626_;
goto v_reusejp_628_;
}
else
{
lean_object* v_reuseFailAlloc_630_; 
v_reuseFailAlloc_630_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_630_, 0, v_a_624_);
v___x_629_ = v_reuseFailAlloc_630_;
goto v_reusejp_628_;
}
v_reusejp_628_:
{
return v___x_629_;
}
}
}
}
}
}
}
}
else
{
uint8_t v___x_632_; lean_object* v___x_633_; lean_object* v___x_635_; 
lean_dec_ref(v___x_530_);
lean_dec_ref(v___x_528_);
lean_dec_ref(v_e_448_);
v___x_632_ = 0;
v___x_633_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_633_, 0, v___x_532_);
lean_ctor_set_uint8(v___x_633_, 1, v___x_632_);
if (v_isShared_527_ == 0)
{
lean_ctor_set(v___x_526_, 0, v___x_633_);
v___x_635_ = v___x_526_;
goto v_reusejp_634_;
}
else
{
lean_object* v_reuseFailAlloc_636_; 
v_reuseFailAlloc_636_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_636_, 0, v___x_633_);
v___x_635_ = v_reuseFailAlloc_636_;
goto v_reusejp_634_;
}
v_reusejp_634_:
{
return v___x_635_;
}
}
}
}
}
else
{
lean_object* v_a_638_; lean_object* v___x_640_; uint8_t v_isShared_641_; uint8_t v_isSharedCheck_645_; 
lean_dec_ref(v_e_448_);
v_a_638_ = lean_ctor_get(v___x_523_, 0);
v_isSharedCheck_645_ = !lean_is_exclusive(v___x_523_);
if (v_isSharedCheck_645_ == 0)
{
v___x_640_ = v___x_523_;
v_isShared_641_ = v_isSharedCheck_645_;
goto v_resetjp_639_;
}
else
{
lean_inc(v_a_638_);
lean_dec(v___x_523_);
v___x_640_ = lean_box(0);
v_isShared_641_ = v_isSharedCheck_645_;
goto v_resetjp_639_;
}
v_resetjp_639_:
{
lean_object* v___x_643_; 
if (v_isShared_641_ == 0)
{
v___x_643_ = v___x_640_;
goto v_reusejp_642_;
}
else
{
lean_object* v_reuseFailAlloc_644_; 
v_reuseFailAlloc_644_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_644_, 0, v_a_638_);
v___x_643_ = v_reuseFailAlloc_644_;
goto v_reusejp_642_;
}
v_reusejp_642_:
{
return v___x_643_;
}
}
}
v___jp_459_:
{
uint8_t v___x_469_; 
v___x_469_ = l_Lean_Expr_isFVar(v_e_448_);
if (v___x_469_ == 0)
{
lean_object* v_dummy_470_; lean_object* v_nargs_471_; lean_object* v___x_472_; lean_object* v___x_473_; lean_object* v___x_474_; lean_object* v___x_475_; 
v_dummy_470_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__0, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__0_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__0);
v_nargs_471_ = l_Lean_Expr_getAppNumArgs(v_e_448_);
lean_inc(v_nargs_471_);
v___x_472_ = lean_mk_array(v_nargs_471_, v_dummy_470_);
v___x_473_ = lean_unsigned_to_nat(1u);
v___x_474_ = lean_nat_sub(v_nargs_471_, v___x_473_);
lean_dec(v_nargs_471_);
v___x_475_ = l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1(v_ctx_447_, v___x_469_, v_e_448_, v___x_472_, v___x_474_, v___y_460_, v___y_461_, v___y_462_, v___y_463_, v___y_464_, v___y_465_, v___y_466_, v___y_467_, v___y_468_);
return v___x_475_;
}
else
{
lean_object* v___x_476_; lean_object* v___x_477_; 
v___x_476_ = l_Lean_Expr_fvarId_x21(v_e_448_);
v___x_477_ = l_Lean_FVarId_getType___redArg(v___x_476_, v___y_465_, v___y_467_, v___y_468_);
if (lean_obj_tag(v___x_477_) == 0)
{
lean_object* v_a_478_; lean_object* v___x_480_; uint8_t v_isShared_481_; uint8_t v_isSharedCheck_514_; 
v_a_478_ = lean_ctor_get(v___x_477_, 0);
v_isSharedCheck_514_ = !lean_is_exclusive(v___x_477_);
if (v_isSharedCheck_514_ == 0)
{
v___x_480_ = v___x_477_;
v_isShared_481_ = v_isSharedCheck_514_;
goto v_resetjp_479_;
}
else
{
lean_inc(v_a_478_);
lean_dec(v___x_477_);
v___x_480_ = lean_box(0);
v_isShared_481_ = v_isSharedCheck_514_;
goto v_resetjp_479_;
}
v_resetjp_479_:
{
uint8_t v___x_482_; 
v___x_482_ = l_Lean_Expr_isProp(v_a_478_);
lean_dec(v_a_478_);
if (v___x_482_ == 0)
{
lean_object* v___x_483_; lean_object* v___x_485_; 
lean_dec_ref(v_e_448_);
v___x_483_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_483_, 0, v___x_482_);
lean_ctor_set_uint8(v___x_483_, 1, v___x_482_);
if (v_isShared_481_ == 0)
{
lean_ctor_set(v___x_480_, 0, v___x_483_);
v___x_485_ = v___x_480_;
goto v_reusejp_484_;
}
else
{
lean_object* v_reuseFailAlloc_486_; 
v_reuseFailAlloc_486_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_486_, 0, v___x_483_);
v___x_485_ = v_reuseFailAlloc_486_;
goto v_reusejp_484_;
}
v_reusejp_484_:
{
return v___x_485_;
}
}
else
{
lean_object* v___x_487_; lean_object* v___x_488_; lean_object* v___x_489_; lean_object* v___x_490_; lean_object* v___x_491_; lean_object* v___x_492_; lean_object* v___x_493_; 
lean_del_object(v___x_480_);
v___x_487_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4);
v___x_488_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__7);
v___x_489_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__6, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__6_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__6);
lean_inc_ref(v_e_448_);
v___x_490_ = l_Lean_Expr_app___override(v___x_489_, v_e_448_);
v___x_491_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__10);
v___x_492_ = l_Lean_mkApp3(v___x_487_, v___x_488_, v___x_490_, v___x_491_);
v___x_493_ = l_Lean_Meta_Sym_shareCommonInc(v___x_492_, v___y_463_, v___y_464_, v___y_465_, v___y_466_, v___y_467_, v___y_468_);
if (lean_obj_tag(v___x_493_) == 0)
{
lean_object* v_a_494_; lean_object* v___x_496_; uint8_t v_isShared_497_; uint8_t v_isSharedCheck_505_; 
v_a_494_ = lean_ctor_get(v___x_493_, 0);
v_isSharedCheck_505_ = !lean_is_exclusive(v___x_493_);
if (v_isSharedCheck_505_ == 0)
{
v___x_496_ = v___x_493_;
v_isShared_497_ = v_isSharedCheck_505_;
goto v_resetjp_495_;
}
else
{
lean_inc(v_a_494_);
lean_dec(v___x_493_);
v___x_496_ = lean_box(0);
v_isShared_497_ = v_isSharedCheck_505_;
goto v_resetjp_495_;
}
v_resetjp_495_:
{
lean_object* v___x_498_; lean_object* v___x_499_; uint8_t v___x_500_; lean_object* v___x_501_; lean_object* v___x_503_; 
v___x_498_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__9, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__9_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__9);
v___x_499_ = l_Lean_Expr_app___override(v___x_498_, v_e_448_);
v___x_500_ = 0;
v___x_501_ = lean_alloc_ctor(1, 2, 2);
lean_ctor_set(v___x_501_, 0, v_a_494_);
lean_ctor_set(v___x_501_, 1, v___x_499_);
lean_ctor_set_uint8(v___x_501_, sizeof(void*)*2, v___x_469_);
lean_ctor_set_uint8(v___x_501_, sizeof(void*)*2 + 1, v___x_500_);
if (v_isShared_497_ == 0)
{
lean_ctor_set(v___x_496_, 0, v___x_501_);
v___x_503_ = v___x_496_;
goto v_reusejp_502_;
}
else
{
lean_object* v_reuseFailAlloc_504_; 
v_reuseFailAlloc_504_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_504_, 0, v___x_501_);
v___x_503_ = v_reuseFailAlloc_504_;
goto v_reusejp_502_;
}
v_reusejp_502_:
{
return v___x_503_;
}
}
}
else
{
lean_object* v_a_506_; lean_object* v___x_508_; uint8_t v_isShared_509_; uint8_t v_isSharedCheck_513_; 
lean_dec_ref(v_e_448_);
v_a_506_ = lean_ctor_get(v___x_493_, 0);
v_isSharedCheck_513_ = !lean_is_exclusive(v___x_493_);
if (v_isSharedCheck_513_ == 0)
{
v___x_508_ = v___x_493_;
v_isShared_509_ = v_isSharedCheck_513_;
goto v_resetjp_507_;
}
else
{
lean_inc(v_a_506_);
lean_dec(v___x_493_);
v___x_508_ = lean_box(0);
v_isShared_509_ = v_isSharedCheck_513_;
goto v_resetjp_507_;
}
v_resetjp_507_:
{
lean_object* v___x_511_; 
if (v_isShared_509_ == 0)
{
v___x_511_ = v___x_508_;
goto v_reusejp_510_;
}
else
{
lean_object* v_reuseFailAlloc_512_; 
v_reuseFailAlloc_512_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_512_, 0, v_a_506_);
v___x_511_ = v_reuseFailAlloc_512_;
goto v_reusejp_510_;
}
v_reusejp_510_:
{
return v___x_511_;
}
}
}
}
}
}
else
{
lean_object* v_a_515_; lean_object* v___x_517_; uint8_t v_isShared_518_; uint8_t v_isSharedCheck_522_; 
lean_dec_ref(v_e_448_);
v_a_515_ = lean_ctor_get(v___x_477_, 0);
v_isSharedCheck_522_ = !lean_is_exclusive(v___x_477_);
if (v_isSharedCheck_522_ == 0)
{
v___x_517_ = v___x_477_;
v_isShared_518_ = v_isSharedCheck_522_;
goto v_resetjp_516_;
}
else
{
lean_inc(v_a_515_);
lean_dec(v___x_477_);
v___x_517_ = lean_box(0);
v_isShared_518_ = v_isSharedCheck_522_;
goto v_resetjp_516_;
}
v_resetjp_516_:
{
lean_object* v___x_520_; 
if (v_isShared_518_ == 0)
{
v___x_520_ = v___x_517_;
goto v_reusejp_519_;
}
else
{
lean_object* v_reuseFailAlloc_521_; 
v_reuseFailAlloc_521_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_521_, 0, v_a_515_);
v___x_520_ = v_reuseFailAlloc_521_;
goto v_reusejp_519_;
}
v_reusejp_519_:
{
return v___x_520_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___boxed(lean_object* v_ctx_646_, lean_object* v_e_647_, lean_object* v_a_648_, lean_object* v_a_649_, lean_object* v_a_650_, lean_object* v_a_651_, lean_object* v_a_652_, lean_object* v_a_653_, lean_object* v_a_654_, lean_object* v_a_655_, lean_object* v_a_656_, lean_object* v_a_657_){
_start:
{
lean_object* v_res_658_; 
v_res_658_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom(v_ctx_646_, v_e_647_, v_a_648_, v_a_649_, v_a_650_, v_a_651_, v_a_652_, v_a_653_, v_a_654_, v_a_655_, v_a_656_);
lean_dec(v_a_656_);
lean_dec_ref(v_a_655_);
lean_dec(v_a_654_);
lean_dec_ref(v_a_653_);
lean_dec(v_a_652_);
lean_dec_ref(v_a_651_);
lean_dec(v_a_650_);
lean_dec_ref(v_a_649_);
lean_dec(v_a_648_);
lean_dec_ref(v_ctx_646_);
return v_res_658_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0(lean_object* v_ctx_659_, uint8_t v___x_660_, lean_object* v_as_661_, size_t v_sz_662_, size_t v_i_663_, lean_object* v_b_664_, lean_object* v___y_665_, lean_object* v___y_666_, lean_object* v___y_667_, lean_object* v___y_668_, lean_object* v___y_669_, lean_object* v___y_670_, lean_object* v___y_671_, lean_object* v___y_672_, lean_object* v___y_673_){
_start:
{
lean_object* v___x_675_; 
v___x_675_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___redArg(v_ctx_659_, v___x_660_, v_as_661_, v_sz_662_, v_i_663_, v_b_664_);
return v___x_675_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0___boxed(lean_object* v_ctx_676_, lean_object* v___x_677_, lean_object* v_as_678_, lean_object* v_sz_679_, lean_object* v_i_680_, lean_object* v_b_681_, lean_object* v___y_682_, lean_object* v___y_683_, lean_object* v___y_684_, lean_object* v___y_685_, lean_object* v___y_686_, lean_object* v___y_687_, lean_object* v___y_688_, lean_object* v___y_689_, lean_object* v___y_690_, lean_object* v___y_691_){
_start:
{
uint8_t v___x_23246__boxed_692_; size_t v_sz_boxed_693_; size_t v_i_boxed_694_; lean_object* v_res_695_; 
v___x_23246__boxed_692_ = lean_unbox(v___x_677_);
v_sz_boxed_693_ = lean_unbox_usize(v_sz_679_);
lean_dec(v_sz_679_);
v_i_boxed_694_ = lean_unbox_usize(v_i_680_);
lean_dec(v_i_680_);
v_res_695_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__0(v_ctx_676_, v___x_23246__boxed_692_, v_as_678_, v_sz_boxed_693_, v_i_boxed_694_, v_b_681_, v___y_682_, v___y_683_, v___y_684_, v___y_685_, v___y_686_, v___y_687_, v___y_688_, v___y_689_, v___y_690_);
lean_dec(v___y_690_);
lean_dec_ref(v___y_689_);
lean_dec(v___y_688_);
lean_dec_ref(v___y_687_);
lean_dec(v___y_686_);
lean_dec_ref(v___y_685_);
lean_dec(v___y_684_);
lean_dec_ref(v___y_683_);
lean_dec(v___y_682_);
lean_dec_ref(v_as_678_);
lean_dec_ref(v_ctx_676_);
return v_res_695_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__0(void){
_start:
{
lean_object* v___x_696_; 
v___x_696_ = l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
return v___x_696_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1(void){
_start:
{
lean_object* v___x_697_; lean_object* v___x_698_; 
v___x_697_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__0, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__0_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__0);
v___x_698_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_698_, 0, v___x_697_);
return v___x_698_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg(lean_object* v_ctx_699_, lean_object* v_x_700_, lean_object* v_a_701_, lean_object* v_a_702_, lean_object* v_a_703_, lean_object* v_a_704_, lean_object* v_a_705_, lean_object* v_a_706_){
_start:
{
lean_object* v___x_708_; lean_object* v___x_709_; lean_object* v___x_710_; 
v___x_708_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1);
v___x_709_ = lean_st_mk_ref(v___x_708_);
lean_inc(v_a_706_);
lean_inc_ref(v_a_705_);
lean_inc(v_a_704_);
lean_inc_ref(v_a_703_);
lean_inc(v_a_702_);
lean_inc_ref(v_a_701_);
lean_inc(v___x_709_);
v___x_710_ = lean_apply_9(v_x_700_, v_ctx_699_, v___x_709_, v_a_701_, v_a_702_, v_a_703_, v_a_704_, v_a_705_, v_a_706_, lean_box(0));
if (lean_obj_tag(v___x_710_) == 0)
{
lean_object* v_a_711_; lean_object* v___x_713_; uint8_t v_isShared_714_; uint8_t v_isSharedCheck_719_; 
v_a_711_ = lean_ctor_get(v___x_710_, 0);
v_isSharedCheck_719_ = !lean_is_exclusive(v___x_710_);
if (v_isSharedCheck_719_ == 0)
{
v___x_713_ = v___x_710_;
v_isShared_714_ = v_isSharedCheck_719_;
goto v_resetjp_712_;
}
else
{
lean_inc(v_a_711_);
lean_dec(v___x_710_);
v___x_713_ = lean_box(0);
v_isShared_714_ = v_isSharedCheck_719_;
goto v_resetjp_712_;
}
v_resetjp_712_:
{
lean_object* v___x_715_; lean_object* v___x_717_; 
v___x_715_ = lean_st_ref_get(v___x_709_);
lean_dec(v___x_709_);
lean_dec(v___x_715_);
if (v_isShared_714_ == 0)
{
v___x_717_ = v___x_713_;
goto v_reusejp_716_;
}
else
{
lean_object* v_reuseFailAlloc_718_; 
v_reuseFailAlloc_718_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_718_, 0, v_a_711_);
v___x_717_ = v_reuseFailAlloc_718_;
goto v_reusejp_716_;
}
v_reusejp_716_:
{
return v___x_717_;
}
}
}
else
{
lean_dec(v___x_709_);
return v___x_710_;
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___boxed(lean_object* v_ctx_720_, lean_object* v_x_721_, lean_object* v_a_722_, lean_object* v_a_723_, lean_object* v_a_724_, lean_object* v_a_725_, lean_object* v_a_726_, lean_object* v_a_727_, lean_object* v_a_728_){
_start:
{
lean_object* v_res_729_; 
v_res_729_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg(v_ctx_720_, v_x_721_, v_a_722_, v_a_723_, v_a_724_, v_a_725_, v_a_726_, v_a_727_);
lean_dec(v_a_727_);
lean_dec_ref(v_a_726_);
lean_dec(v_a_725_);
lean_dec_ref(v_a_724_);
lean_dec(v_a_723_);
lean_dec_ref(v_a_722_);
return v_res_729_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run(lean_object* v_00_u03b1_730_, lean_object* v_ctx_731_, lean_object* v_x_732_, lean_object* v_a_733_, lean_object* v_a_734_, lean_object* v_a_735_, lean_object* v_a_736_, lean_object* v_a_737_, lean_object* v_a_738_){
_start:
{
lean_object* v___x_740_; 
v___x_740_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg(v_ctx_731_, v_x_732_, v_a_733_, v_a_734_, v_a_735_, v_a_736_, v_a_737_, v_a_738_);
return v___x_740_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___boxed(lean_object* v_00_u03b1_741_, lean_object* v_ctx_742_, lean_object* v_x_743_, lean_object* v_a_744_, lean_object* v_a_745_, lean_object* v_a_746_, lean_object* v_a_747_, lean_object* v_a_748_, lean_object* v_a_749_, lean_object* v_a_750_){
_start:
{
lean_object* v_res_751_; 
v_res_751_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run(v_00_u03b1_741_, v_ctx_742_, v_x_743_, v_a_744_, v_a_745_, v_a_746_, v_a_747_, v_a_748_, v_a_749_);
lean_dec(v_a_749_);
lean_dec_ref(v_a_748_);
lean_dec(v_a_747_);
lean_dec_ref(v_a_746_);
lean_dec(v_a_745_);
lean_dec_ref(v_a_744_);
return v_res_751_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap___redArg(lean_object* v_varMap_752_, lean_object* v_x_753_, lean_object* v_a_754_, lean_object* v_a_755_, lean_object* v_a_756_, lean_object* v_a_757_, lean_object* v_a_758_, lean_object* v_a_759_, lean_object* v_a_760_, lean_object* v_a_761_){
_start:
{
lean_object* v_predInfo_763_; lean_object* v_sortInfo_764_; lean_object* v_sortMap_765_; lean_object* v___x_766_; lean_object* v___x_767_; 
v_predInfo_763_ = lean_ctor_get(v_a_754_, 0);
v_sortInfo_764_ = lean_ctor_get(v_a_754_, 1);
v_sortMap_765_ = lean_ctor_get(v_a_754_, 2);
lean_inc_ref(v_sortMap_765_);
lean_inc_ref(v_sortInfo_764_);
lean_inc_ref(v_predInfo_763_);
v___x_766_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_766_, 0, v_predInfo_763_);
lean_ctor_set(v___x_766_, 1, v_sortInfo_764_);
lean_ctor_set(v___x_766_, 2, v_sortMap_765_);
lean_ctor_set(v___x_766_, 3, v_varMap_752_);
lean_inc(v_a_761_);
lean_inc_ref(v_a_760_);
lean_inc(v_a_759_);
lean_inc_ref(v_a_758_);
lean_inc(v_a_757_);
lean_inc_ref(v_a_756_);
lean_inc(v_a_755_);
v___x_767_ = lean_apply_9(v_x_753_, v___x_766_, v_a_755_, v_a_756_, v_a_757_, v_a_758_, v_a_759_, v_a_760_, v_a_761_, lean_box(0));
return v___x_767_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap___redArg___boxed(lean_object* v_varMap_768_, lean_object* v_x_769_, lean_object* v_a_770_, lean_object* v_a_771_, lean_object* v_a_772_, lean_object* v_a_773_, lean_object* v_a_774_, lean_object* v_a_775_, lean_object* v_a_776_, lean_object* v_a_777_, lean_object* v_a_778_){
_start:
{
lean_object* v_res_779_; 
v_res_779_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap___redArg(v_varMap_768_, v_x_769_, v_a_770_, v_a_771_, v_a_772_, v_a_773_, v_a_774_, v_a_775_, v_a_776_, v_a_777_);
lean_dec(v_a_777_);
lean_dec_ref(v_a_776_);
lean_dec(v_a_775_);
lean_dec_ref(v_a_774_);
lean_dec(v_a_773_);
lean_dec_ref(v_a_772_);
lean_dec(v_a_771_);
lean_dec_ref(v_a_770_);
return v_res_779_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap(lean_object* v_00_u03b1_780_, lean_object* v_varMap_781_, lean_object* v_x_782_, lean_object* v_a_783_, lean_object* v_a_784_, lean_object* v_a_785_, lean_object* v_a_786_, lean_object* v_a_787_, lean_object* v_a_788_, lean_object* v_a_789_, lean_object* v_a_790_){
_start:
{
lean_object* v_predInfo_792_; lean_object* v_sortInfo_793_; lean_object* v_sortMap_794_; lean_object* v___x_795_; lean_object* v___x_796_; 
v_predInfo_792_ = lean_ctor_get(v_a_783_, 0);
v_sortInfo_793_ = lean_ctor_get(v_a_783_, 1);
v_sortMap_794_ = lean_ctor_get(v_a_783_, 2);
lean_inc_ref(v_sortMap_794_);
lean_inc_ref(v_sortInfo_793_);
lean_inc_ref(v_predInfo_792_);
v___x_795_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_795_, 0, v_predInfo_792_);
lean_ctor_set(v___x_795_, 1, v_sortInfo_793_);
lean_ctor_set(v___x_795_, 2, v_sortMap_794_);
lean_ctor_set(v___x_795_, 3, v_varMap_781_);
lean_inc(v_a_790_);
lean_inc_ref(v_a_789_);
lean_inc(v_a_788_);
lean_inc_ref(v_a_787_);
lean_inc(v_a_786_);
lean_inc_ref(v_a_785_);
lean_inc(v_a_784_);
v___x_796_ = lean_apply_9(v_x_782_, v___x_795_, v_a_784_, v_a_785_, v_a_786_, v_a_787_, v_a_788_, v_a_789_, v_a_790_, lean_box(0));
return v___x_796_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap___boxed(lean_object* v_00_u03b1_797_, lean_object* v_varMap_798_, lean_object* v_x_799_, lean_object* v_a_800_, lean_object* v_a_801_, lean_object* v_a_802_, lean_object* v_a_803_, lean_object* v_a_804_, lean_object* v_a_805_, lean_object* v_a_806_, lean_object* v_a_807_, lean_object* v_a_808_){
_start:
{
lean_object* v_res_809_; 
v_res_809_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_withVarMap(v_00_u03b1_797_, v_varMap_798_, v_x_799_, v_a_800_, v_a_801_, v_a_802_, v_a_803_, v_a_804_, v_a_805_, v_a_806_, v_a_807_);
lean_dec(v_a_807_);
lean_dec_ref(v_a_806_);
lean_dec(v_a_805_);
lean_dec_ref(v_a_804_);
lean_dec(v_a_803_);
lean_dec_ref(v_a_802_);
lean_dec(v_a_801_);
lean_dec_ref(v_a_800_);
return v_res_809_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1(void){
_start:
{
lean_object* v___x_811_; lean_object* v___f_812_; 
v___x_811_ = lean_alloc_closure((void*)(l_Lean_Meta_Tactic_BVDecide_EPR_instDecidableEqSortId___boxed), 2, 0);
v___f_812_ = lean_alloc_closure((void*)(l_instBEqOfDecidableEq___redArg___lam__0___boxed), 3, 1);
lean_closure_set(v___f_812_, 0, v___x_811_);
return v___f_812_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg(lean_object* v_sort_813_, lean_object* v_a_814_){
_start:
{
lean_object* v_sortInfo_816_; lean_object* v___x_817_; lean_object* v___x_818_; lean_object* v___f_819_; lean_object* v___x_820_; lean_object* v___x_821_; 
v_sortInfo_816_ = lean_ctor_get(v_a_814_, 1);
v___x_817_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__0));
v___x_818_ = l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedBvSortInfo_default;
v___f_819_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1);
v___x_820_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___redArg(v___f_819_, v___x_817_, v___x_818_, v_sortInfo_816_, v_sort_813_);
v___x_821_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_821_, 0, v___x_820_);
return v___x_821_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___boxed(lean_object* v_sort_822_, lean_object* v_a_823_, lean_object* v_a_824_){
_start:
{
lean_object* v_res_825_; 
v_res_825_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg(v_sort_822_, v_a_823_);
lean_dec_ref(v_a_823_);
return v_res_825_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo(lean_object* v_sort_826_, lean_object* v_a_827_, lean_object* v_a_828_, lean_object* v_a_829_, lean_object* v_a_830_, lean_object* v_a_831_, lean_object* v_a_832_, lean_object* v_a_833_, lean_object* v_a_834_){
_start:
{
lean_object* v_sortInfo_836_; lean_object* v___x_837_; lean_object* v___x_838_; lean_object* v___f_839_; lean_object* v___x_840_; lean_object* v___x_841_; 
v_sortInfo_836_ = lean_ctor_get(v_a_827_, 1);
v___x_837_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__0));
v___x_838_ = l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedBvSortInfo_default;
v___f_839_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___redArg___closed__1);
v___x_840_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___redArg(v___f_839_, v___x_837_, v___x_838_, v_sortInfo_836_, v_sort_826_);
v___x_841_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_841_, 0, v___x_840_);
return v___x_841_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo___boxed(lean_object* v_sort_842_, lean_object* v_a_843_, lean_object* v_a_844_, lean_object* v_a_845_, lean_object* v_a_846_, lean_object* v_a_847_, lean_object* v_a_848_, lean_object* v_a_849_, lean_object* v_a_850_, lean_object* v_a_851_){
_start:
{
lean_object* v_res_852_; 
v_res_852_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_getSortInfo(v_sort_842_, v_a_843_, v_a_844_, v_a_845_, v_a_846_, v_a_847_, v_a_848_, v_a_849_, v_a_850_);
lean_dec(v_a_850_);
lean_dec_ref(v_a_849_);
lean_dec(v_a_848_);
lean_dec_ref(v_a_847_);
lean_dec(v_a_846_);
lean_dec_ref(v_a_845_);
lean_dec(v_a_844_);
lean_dec_ref(v_a_843_);
return v_res_852_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___redArg(lean_object* v_a_853_){
_start:
{
lean_object* v___x_855_; lean_object* v___x_856_; lean_object* v___x_857_; lean_object* v___x_858_; 
v___x_855_ = lean_st_ref_take(v_a_853_);
v___x_856_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1);
v___x_857_ = lean_st_ref_put(v_a_853_, v___x_856_);
v___x_858_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_858_, 0, v___x_855_);
return v___x_858_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___redArg___boxed(lean_object* v_a_859_, lean_object* v_a_860_){
_start:
{
lean_object* v_res_861_; 
v_res_861_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___redArg(v_a_859_);
lean_dec(v_a_859_);
return v_res_861_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache(lean_object* v_a_862_, lean_object* v_a_863_, lean_object* v_a_864_, lean_object* v_a_865_, lean_object* v_a_866_, lean_object* v_a_867_, lean_object* v_a_868_, lean_object* v_a_869_){
_start:
{
lean_object* v___x_871_; 
v___x_871_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___redArg(v_a_863_);
return v___x_871_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___boxed(lean_object* v_a_872_, lean_object* v_a_873_, lean_object* v_a_874_, lean_object* v_a_875_, lean_object* v_a_876_, lean_object* v_a_877_, lean_object* v_a_878_, lean_object* v_a_879_, lean_object* v_a_880_){
_start:
{
lean_object* v_res_881_; 
v_res_881_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache(v_a_872_, v_a_873_, v_a_874_, v_a_875_, v_a_876_, v_a_877_, v_a_878_, v_a_879_);
lean_dec(v_a_879_);
lean_dec_ref(v_a_878_);
lean_dec(v_a_877_);
lean_dec_ref(v_a_876_);
lean_dec(v_a_875_);
lean_dec_ref(v_a_874_);
lean_dec(v_a_873_);
lean_dec_ref(v_a_872_);
return v_res_881_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0(lean_object* v_x_884_, lean_object* v___y_885_, lean_object* v___y_886_, lean_object* v___y_887_, lean_object* v___y_888_, lean_object* v___y_889_, lean_object* v___y_890_, lean_object* v___y_891_, lean_object* v___y_892_, lean_object* v___y_893_){
_start:
{
lean_object* v___x_895_; lean_object* v___x_896_; 
v___x_895_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0___closed__0));
v___x_896_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_896_, 0, v___x_895_);
return v___x_896_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0___boxed(lean_object* v_x_897_, lean_object* v___y_898_, lean_object* v___y_899_, lean_object* v___y_900_, lean_object* v___y_901_, lean_object* v___y_902_, lean_object* v___y_903_, lean_object* v___y_904_, lean_object* v___y_905_, lean_object* v___y_906_, lean_object* v___y_907_){
_start:
{
lean_object* v_res_908_; 
v_res_908_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___lam__0(v_x_897_, v___y_898_, v___y_899_, v___y_900_, v___y_901_, v___y_902_, v___y_903_, v___y_904_, v___y_905_, v___y_906_);
lean_dec(v___y_906_);
lean_dec_ref(v___y_905_);
lean_dec(v___y_904_);
lean_dec_ref(v___y_903_);
lean_dec(v___y_902_);
lean_dec_ref(v___y_901_);
lean_dec(v___y_900_);
lean_dec_ref(v___y_899_);
lean_dec(v___y_898_);
lean_dec_ref(v_x_897_);
return v_res_908_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__4(void){
_start:
{
lean_object* v___x_917_; lean_object* v___x_918_; 
v___x_917_ = lean_unsigned_to_nat(0u);
v___x_918_ = l_Lean_Level_ofNat(v___x_917_);
return v___x_918_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__5(void){
_start:
{
lean_object* v___x_919_; lean_object* v___x_920_; lean_object* v___x_921_; 
v___x_919_ = lean_box(0);
v___x_920_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__4, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__4_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__4);
v___x_921_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_921_, 0, v___x_920_);
lean_ctor_set(v___x_921_, 1, v___x_919_);
return v___x_921_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__6(void){
_start:
{
lean_object* v___x_922_; lean_object* v___x_923_; lean_object* v___x_924_; 
v___x_922_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__5, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__5_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__5);
v___x_923_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__3));
v___x_924_ = l_Lean_mkConst(v___x_923_, v___x_922_);
return v___x_924_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp(lean_object* v_type_925_, lean_object* v_value_926_, lean_object* v_a_927_, lean_object* v_a_928_, lean_object* v_a_929_, lean_object* v_a_930_, lean_object* v_a_931_, lean_object* v_a_932_, lean_object* v_a_933_, lean_object* v_a_934_){
_start:
{
lean_object* v___f_936_; lean_object* v___x_937_; lean_object* v___x_938_; lean_object* v___x_939_; lean_object* v_a_940_; lean_object* v___x_941_; lean_object* v___x_942_; lean_object* v___x_943_; lean_object* v___x_944_; lean_object* v___x_945_; lean_object* v___x_946_; 
v___f_936_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__0));
lean_inc_ref(v_a_927_);
v___x_937_ = lean_alloc_closure((void*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___boxed), 12, 1);
lean_closure_set(v___x_937_, 0, v_a_927_);
v___x_938_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_938_, 0, v___x_937_);
lean_ctor_set(v___x_938_, 1, v___f_936_);
v___x_939_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp_takeSimpCache___redArg(v_a_928_);
v_a_940_ = lean_ctor_get(v___x_939_, 0);
lean_inc(v_a_940_);
lean_dec_ref(v___x_939_);
v___x_941_ = lean_unsigned_to_nat(0u);
v___x_942_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg___closed__1);
v___x_943_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_943_, 0, v___x_941_);
lean_ctor_set(v___x_943_, 1, v_a_940_);
lean_ctor_set(v___x_943_, 2, v___x_942_);
lean_ctor_set(v___x_943_, 3, v___x_942_);
lean_inc_ref(v_type_925_);
v___x_944_ = lean_alloc_closure((void*)(l_Lean_Meta_Sym_Simp_simp___boxed), 11, 1);
lean_closure_set(v___x_944_, 0, v_type_925_);
v___x_945_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__1));
v___x_946_ = l_Lean_Meta_Sym_Simp_SimpM_run___redArg(v___x_944_, v___x_938_, v___x_945_, v___x_943_, v_a_929_, v_a_930_, v_a_931_, v_a_932_, v_a_933_, v_a_934_);
if (lean_obj_tag(v___x_946_) == 0)
{
lean_object* v_a_947_; lean_object* v___x_949_; uint8_t v_isShared_950_; uint8_t v_isSharedCheck_976_; 
v_a_947_ = lean_ctor_get(v___x_946_, 0);
v_isSharedCheck_976_ = !lean_is_exclusive(v___x_946_);
if (v_isSharedCheck_976_ == 0)
{
v___x_949_ = v___x_946_;
v_isShared_950_ = v_isSharedCheck_976_;
goto v_resetjp_948_;
}
else
{
lean_inc(v_a_947_);
lean_dec(v___x_946_);
v___x_949_ = lean_box(0);
v_isShared_950_ = v_isSharedCheck_976_;
goto v_resetjp_948_;
}
v_resetjp_948_:
{
lean_object* v_fst_951_; lean_object* v_snd_952_; lean_object* v___x_954_; uint8_t v_isShared_955_; uint8_t v_isSharedCheck_975_; 
v_fst_951_ = lean_ctor_get(v_a_947_, 0);
v_snd_952_ = lean_ctor_get(v_a_947_, 1);
v_isSharedCheck_975_ = !lean_is_exclusive(v_a_947_);
if (v_isSharedCheck_975_ == 0)
{
v___x_954_ = v_a_947_;
v_isShared_955_ = v_isSharedCheck_975_;
goto v_resetjp_953_;
}
else
{
lean_inc(v_snd_952_);
lean_inc(v_fst_951_);
lean_dec(v_a_947_);
v___x_954_ = lean_box(0);
v_isShared_955_ = v_isSharedCheck_975_;
goto v_resetjp_953_;
}
v_resetjp_953_:
{
lean_object* v___x_956_; lean_object* v_persistentCache_957_; lean_object* v___x_958_; 
v___x_956_ = lean_st_ref_take(v_a_928_);
lean_dec(v___x_956_);
v_persistentCache_957_ = lean_ctor_get(v_snd_952_, 1);
lean_inc_ref(v_persistentCache_957_);
lean_dec(v_snd_952_);
v___x_958_ = lean_st_ref_put(v_a_928_, v_persistentCache_957_);
if (lean_obj_tag(v_fst_951_) == 0)
{
lean_object* v___x_960_; 
lean_dec_ref_known(v_fst_951_, 0);
if (v_isShared_955_ == 0)
{
lean_ctor_set(v___x_954_, 1, v_value_926_);
lean_ctor_set(v___x_954_, 0, v_type_925_);
v___x_960_ = v___x_954_;
goto v_reusejp_959_;
}
else
{
lean_object* v_reuseFailAlloc_964_; 
v_reuseFailAlloc_964_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_964_, 0, v_type_925_);
lean_ctor_set(v_reuseFailAlloc_964_, 1, v_value_926_);
v___x_960_ = v_reuseFailAlloc_964_;
goto v_reusejp_959_;
}
v_reusejp_959_:
{
lean_object* v___x_962_; 
if (v_isShared_950_ == 0)
{
lean_ctor_set(v___x_949_, 0, v___x_960_);
v___x_962_ = v___x_949_;
goto v_reusejp_961_;
}
else
{
lean_object* v_reuseFailAlloc_963_; 
v_reuseFailAlloc_963_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_963_, 0, v___x_960_);
v___x_962_ = v_reuseFailAlloc_963_;
goto v_reusejp_961_;
}
v_reusejp_961_:
{
return v___x_962_;
}
}
}
else
{
lean_object* v_e_x27_965_; lean_object* v_proof_966_; lean_object* v___x_967_; lean_object* v___x_968_; lean_object* v___x_970_; 
v_e_x27_965_ = lean_ctor_get(v_fst_951_, 0);
lean_inc_ref_n(v_e_x27_965_, 2);
v_proof_966_ = lean_ctor_get(v_fst_951_, 1);
lean_inc_ref(v_proof_966_);
lean_dec_ref_known(v_fst_951_, 2);
v___x_967_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__6, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__6_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___closed__6);
v___x_968_ = l_Lean_mkApp4(v___x_967_, v_type_925_, v_e_x27_965_, v_proof_966_, v_value_926_);
if (v_isShared_955_ == 0)
{
lean_ctor_set(v___x_954_, 1, v___x_968_);
lean_ctor_set(v___x_954_, 0, v_e_x27_965_);
v___x_970_ = v___x_954_;
goto v_reusejp_969_;
}
else
{
lean_object* v_reuseFailAlloc_974_; 
v_reuseFailAlloc_974_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_974_, 0, v_e_x27_965_);
lean_ctor_set(v_reuseFailAlloc_974_, 1, v___x_968_);
v___x_970_ = v_reuseFailAlloc_974_;
goto v_reusejp_969_;
}
v_reusejp_969_:
{
lean_object* v___x_972_; 
if (v_isShared_950_ == 0)
{
lean_ctor_set(v___x_949_, 0, v___x_970_);
v___x_972_ = v___x_949_;
goto v_reusejp_971_;
}
else
{
lean_object* v_reuseFailAlloc_973_; 
v_reuseFailAlloc_973_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_973_, 0, v___x_970_);
v___x_972_ = v_reuseFailAlloc_973_;
goto v_reusejp_971_;
}
v_reusejp_971_:
{
return v___x_972_;
}
}
}
}
}
}
else
{
lean_object* v_a_977_; lean_object* v___x_979_; uint8_t v_isShared_980_; uint8_t v_isSharedCheck_984_; 
lean_dec_ref(v_value_926_);
lean_dec_ref(v_type_925_);
v_a_977_ = lean_ctor_get(v___x_946_, 0);
v_isSharedCheck_984_ = !lean_is_exclusive(v___x_946_);
if (v_isSharedCheck_984_ == 0)
{
v___x_979_ = v___x_946_;
v_isShared_980_ = v_isSharedCheck_984_;
goto v_resetjp_978_;
}
else
{
lean_inc(v_a_977_);
lean_dec(v___x_946_);
v___x_979_ = lean_box(0);
v_isShared_980_ = v_isSharedCheck_984_;
goto v_resetjp_978_;
}
v_resetjp_978_:
{
lean_object* v___x_982_; 
if (v_isShared_980_ == 0)
{
v___x_982_ = v___x_979_;
goto v_reusejp_981_;
}
else
{
lean_object* v_reuseFailAlloc_983_; 
v_reuseFailAlloc_983_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_983_, 0, v_a_977_);
v___x_982_ = v_reuseFailAlloc_983_;
goto v_reusejp_981_;
}
v_reusejp_981_:
{
return v___x_982_;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp___boxed(lean_object* v_type_985_, lean_object* v_value_986_, lean_object* v_a_987_, lean_object* v_a_988_, lean_object* v_a_989_, lean_object* v_a_990_, lean_object* v_a_991_, lean_object* v_a_992_, lean_object* v_a_993_, lean_object* v_a_994_, lean_object* v_a_995_){
_start:
{
lean_object* v_res_996_; 
v_res_996_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp(v_type_985_, v_value_986_, v_a_987_, v_a_988_, v_a_989_, v_a_990_, v_a_991_, v_a_992_, v_a_993_, v_a_994_);
lean_dec(v_a_994_);
lean_dec_ref(v_a_993_);
lean_dec(v_a_992_);
lean_dec_ref(v_a_991_);
lean_dec(v_a_990_);
lean_dec_ref(v_a_989_);
lean_dec(v_a_988_);
lean_dec_ref(v_a_987_);
return v_res_996_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateGround(lean_object* v_hyp_997_, lean_object* v_a_998_, lean_object* v_a_999_, lean_object* v_a_1000_, lean_object* v_a_1001_, lean_object* v_a_1002_, lean_object* v_a_1003_, lean_object* v_a_1004_, lean_object* v_a_1005_){
_start:
{
lean_object* v_name_1007_; lean_object* v_type_1008_; lean_object* v_value_1009_; lean_object* v_source_1010_; lean_object* v___x_1012_; uint8_t v_isShared_1013_; uint8_t v_isSharedCheck_1036_; 
v_name_1007_ = lean_ctor_get(v_hyp_997_, 0);
v_type_1008_ = lean_ctor_get(v_hyp_997_, 1);
v_value_1009_ = lean_ctor_get(v_hyp_997_, 2);
v_source_1010_ = lean_ctor_get(v_hyp_997_, 3);
v_isSharedCheck_1036_ = !lean_is_exclusive(v_hyp_997_);
if (v_isSharedCheck_1036_ == 0)
{
v___x_1012_ = v_hyp_997_;
v_isShared_1013_ = v_isSharedCheck_1036_;
goto v_resetjp_1011_;
}
else
{
lean_inc(v_source_1010_);
lean_inc(v_value_1009_);
lean_inc(v_type_1008_);
lean_inc(v_name_1007_);
lean_dec(v_hyp_997_);
v___x_1012_ = lean_box(0);
v_isShared_1013_ = v_isSharedCheck_1036_;
goto v_resetjp_1011_;
}
v_resetjp_1011_:
{
lean_object* v___x_1014_; 
v___x_1014_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp(v_type_1008_, v_value_1009_, v_a_998_, v_a_999_, v_a_1000_, v_a_1001_, v_a_1002_, v_a_1003_, v_a_1004_, v_a_1005_);
if (lean_obj_tag(v___x_1014_) == 0)
{
lean_object* v_a_1015_; lean_object* v___x_1017_; uint8_t v_isShared_1018_; uint8_t v_isSharedCheck_1027_; 
v_a_1015_ = lean_ctor_get(v___x_1014_, 0);
v_isSharedCheck_1027_ = !lean_is_exclusive(v___x_1014_);
if (v_isSharedCheck_1027_ == 0)
{
v___x_1017_ = v___x_1014_;
v_isShared_1018_ = v_isSharedCheck_1027_;
goto v_resetjp_1016_;
}
else
{
lean_inc(v_a_1015_);
lean_dec(v___x_1014_);
v___x_1017_ = lean_box(0);
v_isShared_1018_ = v_isSharedCheck_1027_;
goto v_resetjp_1016_;
}
v_resetjp_1016_:
{
lean_object* v_fst_1019_; lean_object* v_snd_1020_; lean_object* v___x_1022_; 
v_fst_1019_ = lean_ctor_get(v_a_1015_, 0);
lean_inc(v_fst_1019_);
v_snd_1020_ = lean_ctor_get(v_a_1015_, 1);
lean_inc(v_snd_1020_);
lean_dec(v_a_1015_);
if (v_isShared_1013_ == 0)
{
lean_ctor_set(v___x_1012_, 2, v_snd_1020_);
lean_ctor_set(v___x_1012_, 1, v_fst_1019_);
v___x_1022_ = v___x_1012_;
goto v_reusejp_1021_;
}
else
{
lean_object* v_reuseFailAlloc_1026_; 
v_reuseFailAlloc_1026_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_1026_, 0, v_name_1007_);
lean_ctor_set(v_reuseFailAlloc_1026_, 1, v_fst_1019_);
lean_ctor_set(v_reuseFailAlloc_1026_, 2, v_snd_1020_);
lean_ctor_set(v_reuseFailAlloc_1026_, 3, v_source_1010_);
v___x_1022_ = v_reuseFailAlloc_1026_;
goto v_reusejp_1021_;
}
v_reusejp_1021_:
{
lean_object* v___x_1024_; 
if (v_isShared_1018_ == 0)
{
lean_ctor_set(v___x_1017_, 0, v___x_1022_);
v___x_1024_ = v___x_1017_;
goto v_reusejp_1023_;
}
else
{
lean_object* v_reuseFailAlloc_1025_; 
v_reuseFailAlloc_1025_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1025_, 0, v___x_1022_);
v___x_1024_ = v_reuseFailAlloc_1025_;
goto v_reusejp_1023_;
}
v_reusejp_1023_:
{
return v___x_1024_;
}
}
}
}
else
{
lean_object* v_a_1028_; lean_object* v___x_1030_; uint8_t v_isShared_1031_; uint8_t v_isSharedCheck_1035_; 
lean_del_object(v___x_1012_);
lean_dec(v_source_1010_);
lean_dec(v_name_1007_);
v_a_1028_ = lean_ctor_get(v___x_1014_, 0);
v_isSharedCheck_1035_ = !lean_is_exclusive(v___x_1014_);
if (v_isSharedCheck_1035_ == 0)
{
v___x_1030_ = v___x_1014_;
v_isShared_1031_ = v_isSharedCheck_1035_;
goto v_resetjp_1029_;
}
else
{
lean_inc(v_a_1028_);
lean_dec(v___x_1014_);
v___x_1030_ = lean_box(0);
v_isShared_1031_ = v_isSharedCheck_1035_;
goto v_resetjp_1029_;
}
v_resetjp_1029_:
{
lean_object* v___x_1033_; 
if (v_isShared_1031_ == 0)
{
v___x_1033_ = v___x_1030_;
goto v_reusejp_1032_;
}
else
{
lean_object* v_reuseFailAlloc_1034_; 
v_reuseFailAlloc_1034_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1034_, 0, v_a_1028_);
v___x_1033_ = v_reuseFailAlloc_1034_;
goto v_reusejp_1032_;
}
v_reusejp_1032_:
{
return v___x_1033_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateGround___boxed(lean_object* v_hyp_1037_, lean_object* v_a_1038_, lean_object* v_a_1039_, lean_object* v_a_1040_, lean_object* v_a_1041_, lean_object* v_a_1042_, lean_object* v_a_1043_, lean_object* v_a_1044_, lean_object* v_a_1045_, lean_object* v_a_1046_){
_start:
{
lean_object* v_res_1047_; 
v_res_1047_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateGround(v_hyp_1037_, v_a_1038_, v_a_1039_, v_a_1040_, v_a_1041_, v_a_1042_, v_a_1043_, v_a_1044_, v_a_1045_);
lean_dec(v_a_1045_);
lean_dec_ref(v_a_1044_);
lean_dec(v_a_1043_);
lean_dec_ref(v_a_1042_);
lean_dec(v_a_1041_);
lean_dec_ref(v_a_1040_);
lean_dec(v_a_1039_);
lean_dec_ref(v_a_1038_);
return v_res_1047_;
}
}
static lean_object* _init_l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0(void){
_start:
{
lean_object* v___x_1048_; 
v___x_1048_ = l_instMonadEIO___redArg();
return v___x_1048_;
}
}
LEAN_EXPORT lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1(lean_object* v_msg_1053_, lean_object* v___y_1054_, lean_object* v___y_1055_, lean_object* v___y_1056_, lean_object* v___y_1057_, lean_object* v___y_1058_, lean_object* v___y_1059_, lean_object* v___y_1060_, lean_object* v___y_1061_){
_start:
{
lean_object* v___x_1063_; lean_object* v___x_1064_; lean_object* v_toApplicative_1065_; lean_object* v___x_1067_; uint8_t v_isShared_1068_; uint8_t v_isSharedCheck_1130_; 
v___x_1063_ = lean_obj_once(&l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0, &l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0_once, _init_l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0);
v___x_1064_ = l_StateRefT_x27_instMonad___redArg(v___x_1063_);
v_toApplicative_1065_ = lean_ctor_get(v___x_1064_, 0);
v_isSharedCheck_1130_ = !lean_is_exclusive(v___x_1064_);
if (v_isSharedCheck_1130_ == 0)
{
lean_object* v_unused_1131_; 
v_unused_1131_ = lean_ctor_get(v___x_1064_, 1);
lean_dec(v_unused_1131_);
v___x_1067_ = v___x_1064_;
v_isShared_1068_ = v_isSharedCheck_1130_;
goto v_resetjp_1066_;
}
else
{
lean_inc(v_toApplicative_1065_);
lean_dec(v___x_1064_);
v___x_1067_ = lean_box(0);
v_isShared_1068_ = v_isSharedCheck_1130_;
goto v_resetjp_1066_;
}
v_resetjp_1066_:
{
lean_object* v_toFunctor_1069_; lean_object* v_toSeq_1070_; lean_object* v_toSeqLeft_1071_; lean_object* v_toSeqRight_1072_; lean_object* v___x_1074_; uint8_t v_isShared_1075_; uint8_t v_isSharedCheck_1128_; 
v_toFunctor_1069_ = lean_ctor_get(v_toApplicative_1065_, 0);
v_toSeq_1070_ = lean_ctor_get(v_toApplicative_1065_, 2);
v_toSeqLeft_1071_ = lean_ctor_get(v_toApplicative_1065_, 3);
v_toSeqRight_1072_ = lean_ctor_get(v_toApplicative_1065_, 4);
v_isSharedCheck_1128_ = !lean_is_exclusive(v_toApplicative_1065_);
if (v_isSharedCheck_1128_ == 0)
{
lean_object* v_unused_1129_; 
v_unused_1129_ = lean_ctor_get(v_toApplicative_1065_, 1);
lean_dec(v_unused_1129_);
v___x_1074_ = v_toApplicative_1065_;
v_isShared_1075_ = v_isSharedCheck_1128_;
goto v_resetjp_1073_;
}
else
{
lean_inc(v_toSeqRight_1072_);
lean_inc(v_toSeqLeft_1071_);
lean_inc(v_toSeq_1070_);
lean_inc(v_toFunctor_1069_);
lean_dec(v_toApplicative_1065_);
v___x_1074_ = lean_box(0);
v_isShared_1075_ = v_isSharedCheck_1128_;
goto v_resetjp_1073_;
}
v_resetjp_1073_:
{
lean_object* v___f_1076_; lean_object* v___f_1077_; lean_object* v___f_1078_; lean_object* v___f_1079_; lean_object* v___x_1080_; lean_object* v___f_1081_; lean_object* v___f_1082_; lean_object* v___f_1083_; lean_object* v___x_1085_; 
v___f_1076_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__1));
v___f_1077_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__2));
lean_inc_ref(v_toFunctor_1069_);
v___f_1078_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__0), 6, 1);
lean_closure_set(v___f_1078_, 0, v_toFunctor_1069_);
v___f_1079_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1079_, 0, v_toFunctor_1069_);
v___x_1080_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1080_, 0, v___f_1078_);
lean_ctor_set(v___x_1080_, 1, v___f_1079_);
v___f_1081_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1081_, 0, v_toSeqRight_1072_);
v___f_1082_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__3), 6, 1);
lean_closure_set(v___f_1082_, 0, v_toSeqLeft_1071_);
v___f_1083_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__4), 6, 1);
lean_closure_set(v___f_1083_, 0, v_toSeq_1070_);
if (v_isShared_1075_ == 0)
{
lean_ctor_set(v___x_1074_, 4, v___f_1081_);
lean_ctor_set(v___x_1074_, 3, v___f_1082_);
lean_ctor_set(v___x_1074_, 2, v___f_1083_);
lean_ctor_set(v___x_1074_, 1, v___f_1076_);
lean_ctor_set(v___x_1074_, 0, v___x_1080_);
v___x_1085_ = v___x_1074_;
goto v_reusejp_1084_;
}
else
{
lean_object* v_reuseFailAlloc_1127_; 
v_reuseFailAlloc_1127_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v_reuseFailAlloc_1127_, 0, v___x_1080_);
lean_ctor_set(v_reuseFailAlloc_1127_, 1, v___f_1076_);
lean_ctor_set(v_reuseFailAlloc_1127_, 2, v___f_1083_);
lean_ctor_set(v_reuseFailAlloc_1127_, 3, v___f_1082_);
lean_ctor_set(v_reuseFailAlloc_1127_, 4, v___f_1081_);
v___x_1085_ = v_reuseFailAlloc_1127_;
goto v_reusejp_1084_;
}
v_reusejp_1084_:
{
lean_object* v___x_1087_; 
if (v_isShared_1068_ == 0)
{
lean_ctor_set(v___x_1067_, 1, v___f_1077_);
lean_ctor_set(v___x_1067_, 0, v___x_1085_);
v___x_1087_ = v___x_1067_;
goto v_reusejp_1086_;
}
else
{
lean_object* v_reuseFailAlloc_1126_; 
v_reuseFailAlloc_1126_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1126_, 0, v___x_1085_);
lean_ctor_set(v_reuseFailAlloc_1126_, 1, v___f_1077_);
v___x_1087_ = v_reuseFailAlloc_1126_;
goto v_reusejp_1086_;
}
v_reusejp_1086_:
{
lean_object* v___x_1088_; lean_object* v_toApplicative_1089_; lean_object* v___x_1091_; uint8_t v_isShared_1092_; uint8_t v_isSharedCheck_1124_; 
v___x_1088_ = l_StateRefT_x27_instMonad___redArg(v___x_1087_);
v_toApplicative_1089_ = lean_ctor_get(v___x_1088_, 0);
v_isSharedCheck_1124_ = !lean_is_exclusive(v___x_1088_);
if (v_isSharedCheck_1124_ == 0)
{
lean_object* v_unused_1125_; 
v_unused_1125_ = lean_ctor_get(v___x_1088_, 1);
lean_dec(v_unused_1125_);
v___x_1091_ = v___x_1088_;
v_isShared_1092_ = v_isSharedCheck_1124_;
goto v_resetjp_1090_;
}
else
{
lean_inc(v_toApplicative_1089_);
lean_dec(v___x_1088_);
v___x_1091_ = lean_box(0);
v_isShared_1092_ = v_isSharedCheck_1124_;
goto v_resetjp_1090_;
}
v_resetjp_1090_:
{
lean_object* v_toFunctor_1093_; lean_object* v_toSeq_1094_; lean_object* v_toSeqLeft_1095_; lean_object* v_toSeqRight_1096_; lean_object* v___x_1098_; uint8_t v_isShared_1099_; uint8_t v_isSharedCheck_1122_; 
v_toFunctor_1093_ = lean_ctor_get(v_toApplicative_1089_, 0);
v_toSeq_1094_ = lean_ctor_get(v_toApplicative_1089_, 2);
v_toSeqLeft_1095_ = lean_ctor_get(v_toApplicative_1089_, 3);
v_toSeqRight_1096_ = lean_ctor_get(v_toApplicative_1089_, 4);
v_isSharedCheck_1122_ = !lean_is_exclusive(v_toApplicative_1089_);
if (v_isSharedCheck_1122_ == 0)
{
lean_object* v_unused_1123_; 
v_unused_1123_ = lean_ctor_get(v_toApplicative_1089_, 1);
lean_dec(v_unused_1123_);
v___x_1098_ = v_toApplicative_1089_;
v_isShared_1099_ = v_isSharedCheck_1122_;
goto v_resetjp_1097_;
}
else
{
lean_inc(v_toSeqRight_1096_);
lean_inc(v_toSeqLeft_1095_);
lean_inc(v_toSeq_1094_);
lean_inc(v_toFunctor_1093_);
lean_dec(v_toApplicative_1089_);
v___x_1098_ = lean_box(0);
v_isShared_1099_ = v_isSharedCheck_1122_;
goto v_resetjp_1097_;
}
v_resetjp_1097_:
{
lean_object* v___f_1100_; lean_object* v___f_1101_; lean_object* v___f_1102_; lean_object* v___f_1103_; lean_object* v___x_1104_; lean_object* v___f_1105_; lean_object* v___f_1106_; lean_object* v___f_1107_; lean_object* v___x_1109_; 
v___f_1100_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__3));
v___f_1101_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__4));
lean_inc_ref(v_toFunctor_1093_);
v___f_1102_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__0), 6, 1);
lean_closure_set(v___f_1102_, 0, v_toFunctor_1093_);
v___f_1103_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1103_, 0, v_toFunctor_1093_);
v___x_1104_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1104_, 0, v___f_1102_);
lean_ctor_set(v___x_1104_, 1, v___f_1103_);
v___f_1105_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1105_, 0, v_toSeqRight_1096_);
v___f_1106_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__3), 6, 1);
lean_closure_set(v___f_1106_, 0, v_toSeqLeft_1095_);
v___f_1107_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__4), 6, 1);
lean_closure_set(v___f_1107_, 0, v_toSeq_1094_);
if (v_isShared_1099_ == 0)
{
lean_ctor_set(v___x_1098_, 4, v___f_1105_);
lean_ctor_set(v___x_1098_, 3, v___f_1106_);
lean_ctor_set(v___x_1098_, 2, v___f_1107_);
lean_ctor_set(v___x_1098_, 1, v___f_1100_);
lean_ctor_set(v___x_1098_, 0, v___x_1104_);
v___x_1109_ = v___x_1098_;
goto v_reusejp_1108_;
}
else
{
lean_object* v_reuseFailAlloc_1121_; 
v_reuseFailAlloc_1121_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v_reuseFailAlloc_1121_, 0, v___x_1104_);
lean_ctor_set(v_reuseFailAlloc_1121_, 1, v___f_1100_);
lean_ctor_set(v_reuseFailAlloc_1121_, 2, v___f_1107_);
lean_ctor_set(v_reuseFailAlloc_1121_, 3, v___f_1106_);
lean_ctor_set(v_reuseFailAlloc_1121_, 4, v___f_1105_);
v___x_1109_ = v_reuseFailAlloc_1121_;
goto v_reusejp_1108_;
}
v_reusejp_1108_:
{
lean_object* v___x_1111_; 
if (v_isShared_1092_ == 0)
{
lean_ctor_set(v___x_1091_, 1, v___f_1101_);
lean_ctor_set(v___x_1091_, 0, v___x_1109_);
v___x_1111_ = v___x_1091_;
goto v_reusejp_1110_;
}
else
{
lean_object* v_reuseFailAlloc_1120_; 
v_reuseFailAlloc_1120_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1120_, 0, v___x_1109_);
lean_ctor_set(v_reuseFailAlloc_1120_, 1, v___f_1101_);
v___x_1111_ = v_reuseFailAlloc_1120_;
goto v_reusejp_1110_;
}
v_reusejp_1110_:
{
lean_object* v___x_1112_; lean_object* v___x_1113_; lean_object* v___x_1114_; lean_object* v___x_1115_; lean_object* v___x_1116_; lean_object* v___f_1117_; lean_object* v___x_13763__overap_1118_; lean_object* v___x_1119_; 
v___x_1112_ = l_StateRefT_x27_instMonad___redArg(v___x_1111_);
v___x_1113_ = l_ReaderT_instMonad___redArg(v___x_1112_);
v___x_1114_ = l_StateRefT_x27_instMonad___redArg(v___x_1113_);
v___x_1115_ = l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedQuantifiedFact_default;
v___x_1116_ = l_instInhabitedOfMonad___redArg(v___x_1114_, v___x_1115_);
v___f_1117_ = lean_alloc_closure((void*)(l_instInhabitedReaderT___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_1117_, 0, v___x_1116_);
v___x_13763__overap_1118_ = lean_panic_fn_borrowed(v___f_1117_, v_msg_1053_);
lean_dec_ref(v___f_1117_);
lean_inc(v___y_1061_);
lean_inc_ref(v___y_1060_);
lean_inc(v___y_1059_);
lean_inc_ref(v___y_1058_);
lean_inc(v___y_1057_);
lean_inc_ref(v___y_1056_);
lean_inc(v___y_1055_);
lean_inc_ref(v___y_1054_);
v___x_1119_ = lean_apply_9(v___x_13763__overap_1118_, v___y_1054_, v___y_1055_, v___y_1056_, v___y_1057_, v___y_1058_, v___y_1059_, v___y_1060_, v___y_1061_, lean_box(0));
return v___x_1119_;
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___boxed(lean_object* v_msg_1132_, lean_object* v___y_1133_, lean_object* v___y_1134_, lean_object* v___y_1135_, lean_object* v___y_1136_, lean_object* v___y_1137_, lean_object* v___y_1138_, lean_object* v___y_1139_, lean_object* v___y_1140_, lean_object* v___y_1141_){
_start:
{
lean_object* v_res_1142_; 
v_res_1142_ = l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1(v_msg_1132_, v___y_1133_, v___y_1134_, v___y_1135_, v___y_1136_, v___y_1137_, v___y_1138_, v___y_1139_, v___y_1140_);
lean_dec(v___y_1140_);
lean_dec_ref(v___y_1139_);
lean_dec(v___y_1138_);
lean_dec_ref(v___y_1137_);
lean_dec(v___y_1136_);
lean_dec_ref(v___y_1135_);
lean_dec(v___y_1134_);
lean_dec_ref(v___y_1133_);
return v_res_1142_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___lam__0(lean_object* v_k_1143_, lean_object* v___y_1144_, lean_object* v___y_1145_, lean_object* v___y_1146_, lean_object* v___y_1147_, lean_object* v_b_1148_, lean_object* v_c_1149_, lean_object* v___y_1150_, lean_object* v___y_1151_, lean_object* v___y_1152_, lean_object* v___y_1153_){
_start:
{
lean_object* v___x_1155_; 
lean_inc(v___y_1153_);
lean_inc_ref(v___y_1152_);
lean_inc(v___y_1151_);
lean_inc_ref(v___y_1150_);
lean_inc(v___y_1147_);
lean_inc_ref(v___y_1146_);
lean_inc(v___y_1145_);
lean_inc_ref(v___y_1144_);
v___x_1155_ = lean_apply_11(v_k_1143_, v_b_1148_, v_c_1149_, v___y_1144_, v___y_1145_, v___y_1146_, v___y_1147_, v___y_1150_, v___y_1151_, v___y_1152_, v___y_1153_, lean_box(0));
return v___x_1155_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___lam__0___boxed(lean_object* v_k_1156_, lean_object* v___y_1157_, lean_object* v___y_1158_, lean_object* v___y_1159_, lean_object* v___y_1160_, lean_object* v_b_1161_, lean_object* v_c_1162_, lean_object* v___y_1163_, lean_object* v___y_1164_, lean_object* v___y_1165_, lean_object* v___y_1166_, lean_object* v___y_1167_){
_start:
{
lean_object* v_res_1168_; 
v_res_1168_ = l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___lam__0(v_k_1156_, v___y_1157_, v___y_1158_, v___y_1159_, v___y_1160_, v_b_1161_, v_c_1162_, v___y_1163_, v___y_1164_, v___y_1165_, v___y_1166_);
lean_dec(v___y_1166_);
lean_dec_ref(v___y_1165_);
lean_dec(v___y_1164_);
lean_dec_ref(v___y_1163_);
lean_dec(v___y_1160_);
lean_dec_ref(v___y_1159_);
lean_dec(v___y_1158_);
lean_dec_ref(v___y_1157_);
return v_res_1168_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg(lean_object* v_type_1169_, lean_object* v_maxFVars_x3f_1170_, lean_object* v_k_1171_, uint8_t v_cleanupAnnotations_1172_, uint8_t v_whnfType_1173_, lean_object* v___y_1174_, lean_object* v___y_1175_, lean_object* v___y_1176_, lean_object* v___y_1177_, lean_object* v___y_1178_, lean_object* v___y_1179_, lean_object* v___y_1180_, lean_object* v___y_1181_){
_start:
{
lean_object* v___f_1183_; lean_object* v___x_1184_; 
lean_inc(v___y_1177_);
lean_inc_ref(v___y_1176_);
lean_inc(v___y_1175_);
lean_inc_ref(v___y_1174_);
v___f_1183_ = lean_alloc_closure((void*)(l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___lam__0___boxed), 12, 5);
lean_closure_set(v___f_1183_, 0, v_k_1171_);
lean_closure_set(v___f_1183_, 1, v___y_1174_);
lean_closure_set(v___f_1183_, 2, v___y_1175_);
lean_closure_set(v___f_1183_, 3, v___y_1176_);
lean_closure_set(v___f_1183_, 4, v___y_1177_);
v___x_1184_ = l___private_Lean_Meta_Basic_0__Lean_Meta_forallTelescopeReducingAux(lean_box(0), v_type_1169_, v_maxFVars_x3f_1170_, v___f_1183_, v_cleanupAnnotations_1172_, v_whnfType_1173_, v___y_1178_, v___y_1179_, v___y_1180_, v___y_1181_);
if (lean_obj_tag(v___x_1184_) == 0)
{
return v___x_1184_;
}
else
{
lean_object* v_a_1185_; lean_object* v___x_1187_; uint8_t v_isShared_1188_; uint8_t v_isSharedCheck_1192_; 
v_a_1185_ = lean_ctor_get(v___x_1184_, 0);
v_isSharedCheck_1192_ = !lean_is_exclusive(v___x_1184_);
if (v_isSharedCheck_1192_ == 0)
{
v___x_1187_ = v___x_1184_;
v_isShared_1188_ = v_isSharedCheck_1192_;
goto v_resetjp_1186_;
}
else
{
lean_inc(v_a_1185_);
lean_dec(v___x_1184_);
v___x_1187_ = lean_box(0);
v_isShared_1188_ = v_isSharedCheck_1192_;
goto v_resetjp_1186_;
}
v_resetjp_1186_:
{
lean_object* v___x_1190_; 
if (v_isShared_1188_ == 0)
{
v___x_1190_ = v___x_1187_;
goto v_reusejp_1189_;
}
else
{
lean_object* v_reuseFailAlloc_1191_; 
v_reuseFailAlloc_1191_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1191_, 0, v_a_1185_);
v___x_1190_ = v_reuseFailAlloc_1191_;
goto v_reusejp_1189_;
}
v_reusejp_1189_:
{
return v___x_1190_;
}
}
}
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg___boxed(lean_object* v_type_1193_, lean_object* v_maxFVars_x3f_1194_, lean_object* v_k_1195_, lean_object* v_cleanupAnnotations_1196_, lean_object* v_whnfType_1197_, lean_object* v___y_1198_, lean_object* v___y_1199_, lean_object* v___y_1200_, lean_object* v___y_1201_, lean_object* v___y_1202_, lean_object* v___y_1203_, lean_object* v___y_1204_, lean_object* v___y_1205_, lean_object* v___y_1206_){
_start:
{
uint8_t v_cleanupAnnotations_boxed_1207_; uint8_t v_whnfType_boxed_1208_; lean_object* v_res_1209_; 
v_cleanupAnnotations_boxed_1207_ = lean_unbox(v_cleanupAnnotations_1196_);
v_whnfType_boxed_1208_ = lean_unbox(v_whnfType_1197_);
v_res_1209_ = l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg(v_type_1193_, v_maxFVars_x3f_1194_, v_k_1195_, v_cleanupAnnotations_boxed_1207_, v_whnfType_boxed_1208_, v___y_1198_, v___y_1199_, v___y_1200_, v___y_1201_, v___y_1202_, v___y_1203_, v___y_1204_, v___y_1205_);
lean_dec(v___y_1205_);
lean_dec_ref(v___y_1204_);
lean_dec(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___y_1199_);
lean_dec_ref(v___y_1198_);
return v_res_1209_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5(lean_object* v_00_u03b1_1210_, lean_object* v_type_1211_, lean_object* v_maxFVars_x3f_1212_, lean_object* v_k_1213_, uint8_t v_cleanupAnnotations_1214_, uint8_t v_whnfType_1215_, lean_object* v___y_1216_, lean_object* v___y_1217_, lean_object* v___y_1218_, lean_object* v___y_1219_, lean_object* v___y_1220_, lean_object* v___y_1221_, lean_object* v___y_1222_, lean_object* v___y_1223_){
_start:
{
lean_object* v___x_1225_; 
v___x_1225_ = l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg(v_type_1211_, v_maxFVars_x3f_1212_, v_k_1213_, v_cleanupAnnotations_1214_, v_whnfType_1215_, v___y_1216_, v___y_1217_, v___y_1218_, v___y_1219_, v___y_1220_, v___y_1221_, v___y_1222_, v___y_1223_);
return v___x_1225_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___boxed(lean_object* v_00_u03b1_1226_, lean_object* v_type_1227_, lean_object* v_maxFVars_x3f_1228_, lean_object* v_k_1229_, lean_object* v_cleanupAnnotations_1230_, lean_object* v_whnfType_1231_, lean_object* v___y_1232_, lean_object* v___y_1233_, lean_object* v___y_1234_, lean_object* v___y_1235_, lean_object* v___y_1236_, lean_object* v___y_1237_, lean_object* v___y_1238_, lean_object* v___y_1239_, lean_object* v___y_1240_){
_start:
{
uint8_t v_cleanupAnnotations_boxed_1241_; uint8_t v_whnfType_boxed_1242_; lean_object* v_res_1243_; 
v_cleanupAnnotations_boxed_1241_ = lean_unbox(v_cleanupAnnotations_1230_);
v_whnfType_boxed_1242_ = lean_unbox(v_whnfType_1231_);
v_res_1243_ = l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5(v_00_u03b1_1226_, v_type_1227_, v_maxFVars_x3f_1228_, v_k_1229_, v_cleanupAnnotations_boxed_1241_, v_whnfType_boxed_1242_, v___y_1232_, v___y_1233_, v___y_1234_, v___y_1235_, v___y_1236_, v___y_1237_, v___y_1238_, v___y_1239_);
lean_dec(v___y_1239_);
lean_dec_ref(v___y_1238_);
lean_dec(v___y_1237_);
lean_dec_ref(v___y_1236_);
lean_dec(v___y_1235_);
lean_dec_ref(v___y_1234_);
lean_dec(v___y_1233_);
lean_dec_ref(v___y_1232_);
return v_res_1243_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4_spec__8___redArg(lean_object* v_x_1244_, lean_object* v_x_1245_){
_start:
{
if (lean_obj_tag(v_x_1245_) == 0)
{
return v_x_1244_;
}
else
{
lean_object* v_key_1246_; lean_object* v_value_1247_; lean_object* v_tail_1248_; lean_object* v___x_1250_; uint8_t v_isShared_1251_; uint8_t v_isSharedCheck_1271_; 
v_key_1246_ = lean_ctor_get(v_x_1245_, 0);
v_value_1247_ = lean_ctor_get(v_x_1245_, 1);
v_tail_1248_ = lean_ctor_get(v_x_1245_, 2);
v_isSharedCheck_1271_ = !lean_is_exclusive(v_x_1245_);
if (v_isSharedCheck_1271_ == 0)
{
v___x_1250_ = v_x_1245_;
v_isShared_1251_ = v_isSharedCheck_1271_;
goto v_resetjp_1249_;
}
else
{
lean_inc(v_tail_1248_);
lean_inc(v_value_1247_);
lean_inc(v_key_1246_);
lean_dec(v_x_1245_);
v___x_1250_ = lean_box(0);
v_isShared_1251_ = v_isSharedCheck_1271_;
goto v_resetjp_1249_;
}
v_resetjp_1249_:
{
lean_object* v___x_1252_; uint64_t v___x_1253_; uint64_t v___x_1254_; uint64_t v___x_1255_; uint64_t v_fold_1256_; uint64_t v___x_1257_; uint64_t v___x_1258_; uint64_t v___x_1259_; size_t v___x_1260_; size_t v___x_1261_; size_t v___x_1262_; size_t v___x_1263_; size_t v___x_1264_; lean_object* v___x_1265_; lean_object* v___x_1267_; 
v___x_1252_ = lean_array_get_size(v_x_1244_);
v___x_1253_ = l_Lean_Expr_hash(v_key_1246_);
v___x_1254_ = 32ULL;
v___x_1255_ = lean_uint64_shift_right(v___x_1253_, v___x_1254_);
v_fold_1256_ = lean_uint64_xor(v___x_1253_, v___x_1255_);
v___x_1257_ = 16ULL;
v___x_1258_ = lean_uint64_shift_right(v_fold_1256_, v___x_1257_);
v___x_1259_ = lean_uint64_xor(v_fold_1256_, v___x_1258_);
v___x_1260_ = lean_uint64_to_usize(v___x_1259_);
v___x_1261_ = lean_usize_of_nat(v___x_1252_);
v___x_1262_ = ((size_t)1ULL);
v___x_1263_ = lean_usize_sub(v___x_1261_, v___x_1262_);
v___x_1264_ = lean_usize_land(v___x_1260_, v___x_1263_);
v___x_1265_ = lean_array_uget_borrowed(v_x_1244_, v___x_1264_);
lean_inc(v___x_1265_);
if (v_isShared_1251_ == 0)
{
lean_ctor_set(v___x_1250_, 2, v___x_1265_);
v___x_1267_ = v___x_1250_;
goto v_reusejp_1266_;
}
else
{
lean_object* v_reuseFailAlloc_1270_; 
v_reuseFailAlloc_1270_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_1270_, 0, v_key_1246_);
lean_ctor_set(v_reuseFailAlloc_1270_, 1, v_value_1247_);
lean_ctor_set(v_reuseFailAlloc_1270_, 2, v___x_1265_);
v___x_1267_ = v_reuseFailAlloc_1270_;
goto v_reusejp_1266_;
}
v_reusejp_1266_:
{
lean_object* v___x_1268_; 
v___x_1268_ = lean_array_uset(v_x_1244_, v___x_1264_, v___x_1267_);
v_x_1244_ = v___x_1268_;
v_x_1245_ = v_tail_1248_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4___redArg(lean_object* v_i_1272_, lean_object* v_source_1273_, lean_object* v_target_1274_){
_start:
{
lean_object* v___x_1275_; uint8_t v___x_1276_; 
v___x_1275_ = lean_array_get_size(v_source_1273_);
v___x_1276_ = lean_nat_dec_lt(v_i_1272_, v___x_1275_);
if (v___x_1276_ == 0)
{
lean_dec_ref(v_source_1273_);
lean_dec(v_i_1272_);
return v_target_1274_;
}
else
{
lean_object* v_es_1277_; lean_object* v___x_1278_; lean_object* v_source_1279_; lean_object* v_target_1280_; lean_object* v___x_1281_; lean_object* v___x_1282_; 
v_es_1277_ = lean_array_fget(v_source_1273_, v_i_1272_);
v___x_1278_ = lean_box(0);
v_source_1279_ = lean_array_fset(v_source_1273_, v_i_1272_, v___x_1278_);
v_target_1280_ = l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4_spec__8___redArg(v_target_1274_, v_es_1277_);
v___x_1281_ = lean_unsigned_to_nat(1u);
v___x_1282_ = lean_nat_add(v_i_1272_, v___x_1281_);
lean_dec(v_i_1272_);
v_i_1272_ = v___x_1282_;
v_source_1273_ = v_source_1279_;
v_target_1274_ = v_target_1280_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1___redArg(lean_object* v_data_1284_){
_start:
{
lean_object* v___x_1285_; lean_object* v___x_1286_; lean_object* v_nbuckets_1287_; lean_object* v___x_1288_; lean_object* v___x_1289_; lean_object* v___x_1290_; lean_object* v___x_1291_; lean_object* v___x_1292_; 
v___x_1285_ = lean_array_get_size(v_data_1284_);
v___x_1286_ = lean_unsigned_to_nat(2u);
v_nbuckets_1287_ = lean_nat_mul(v___x_1285_, v___x_1286_);
v___x_1288_ = lean_unsigned_to_nat(0u);
v___x_1289_ = lean_box(0);
v___x_1290_ = lean_mk_array(v_nbuckets_1287_, v___x_1289_);
v___x_1291_ = lean_array_propagate_mark(v_data_1284_, v___x_1290_);
v___x_1292_ = l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4___redArg(v___x_1288_, v_data_1284_, v___x_1291_);
return v___x_1292_;
}
}
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___redArg(lean_object* v_a_1293_, lean_object* v_x_1294_){
_start:
{
if (lean_obj_tag(v_x_1294_) == 0)
{
uint8_t v___x_1295_; 
v___x_1295_ = 0;
return v___x_1295_;
}
else
{
lean_object* v_key_1296_; lean_object* v_tail_1297_; uint8_t v___x_1298_; 
v_key_1296_ = lean_ctor_get(v_x_1294_, 0);
v_tail_1297_ = lean_ctor_get(v_x_1294_, 2);
v___x_1298_ = lean_expr_eqv(v_key_1296_, v_a_1293_);
if (v___x_1298_ == 0)
{
v_x_1294_ = v_tail_1297_;
goto _start;
}
else
{
return v___x_1298_;
}
}
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___redArg___boxed(lean_object* v_a_1300_, lean_object* v_x_1301_){
_start:
{
uint8_t v_res_1302_; lean_object* v_r_1303_; 
v_res_1302_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___redArg(v_a_1300_, v_x_1301_);
lean_dec(v_x_1301_);
lean_dec_ref(v_a_1300_);
v_r_1303_ = lean_box(v_res_1302_);
return v_r_1303_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__2___redArg(lean_object* v_a_1304_, lean_object* v_b_1305_, lean_object* v_x_1306_){
_start:
{
if (lean_obj_tag(v_x_1306_) == 0)
{
lean_dec(v_b_1305_);
lean_dec_ref(v_a_1304_);
return v_x_1306_;
}
else
{
lean_object* v_key_1307_; lean_object* v_value_1308_; lean_object* v_tail_1309_; lean_object* v___x_1311_; uint8_t v_isShared_1312_; uint8_t v_isSharedCheck_1321_; 
v_key_1307_ = lean_ctor_get(v_x_1306_, 0);
v_value_1308_ = lean_ctor_get(v_x_1306_, 1);
v_tail_1309_ = lean_ctor_get(v_x_1306_, 2);
v_isSharedCheck_1321_ = !lean_is_exclusive(v_x_1306_);
if (v_isSharedCheck_1321_ == 0)
{
v___x_1311_ = v_x_1306_;
v_isShared_1312_ = v_isSharedCheck_1321_;
goto v_resetjp_1310_;
}
else
{
lean_inc(v_tail_1309_);
lean_inc(v_value_1308_);
lean_inc(v_key_1307_);
lean_dec(v_x_1306_);
v___x_1311_ = lean_box(0);
v_isShared_1312_ = v_isSharedCheck_1321_;
goto v_resetjp_1310_;
}
v_resetjp_1310_:
{
uint8_t v___x_1313_; 
v___x_1313_ = lean_expr_eqv(v_key_1307_, v_a_1304_);
if (v___x_1313_ == 0)
{
lean_object* v___x_1314_; lean_object* v___x_1316_; 
v___x_1314_ = l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__2___redArg(v_a_1304_, v_b_1305_, v_tail_1309_);
if (v_isShared_1312_ == 0)
{
lean_ctor_set(v___x_1311_, 2, v___x_1314_);
v___x_1316_ = v___x_1311_;
goto v_reusejp_1315_;
}
else
{
lean_object* v_reuseFailAlloc_1317_; 
v_reuseFailAlloc_1317_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_1317_, 0, v_key_1307_);
lean_ctor_set(v_reuseFailAlloc_1317_, 1, v_value_1308_);
lean_ctor_set(v_reuseFailAlloc_1317_, 2, v___x_1314_);
v___x_1316_ = v_reuseFailAlloc_1317_;
goto v_reusejp_1315_;
}
v_reusejp_1315_:
{
return v___x_1316_;
}
}
else
{
lean_object* v___x_1319_; 
lean_dec(v_value_1308_);
lean_dec(v_key_1307_);
if (v_isShared_1312_ == 0)
{
lean_ctor_set(v___x_1311_, 1, v_b_1305_);
lean_ctor_set(v___x_1311_, 0, v_a_1304_);
v___x_1319_ = v___x_1311_;
goto v_reusejp_1318_;
}
else
{
lean_object* v_reuseFailAlloc_1320_; 
v_reuseFailAlloc_1320_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_1320_, 0, v_a_1304_);
lean_ctor_set(v_reuseFailAlloc_1320_, 1, v_b_1305_);
lean_ctor_set(v_reuseFailAlloc_1320_, 2, v_tail_1309_);
v___x_1319_ = v_reuseFailAlloc_1320_;
goto v_reusejp_1318_;
}
v_reusejp_1318_:
{
return v___x_1319_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0___redArg(lean_object* v_m_1322_, lean_object* v_a_1323_, lean_object* v_b_1324_){
_start:
{
lean_object* v_size_1325_; lean_object* v_buckets_1326_; lean_object* v___x_1328_; uint8_t v_isShared_1329_; uint8_t v_isSharedCheck_1369_; 
v_size_1325_ = lean_ctor_get(v_m_1322_, 0);
v_buckets_1326_ = lean_ctor_get(v_m_1322_, 1);
v_isSharedCheck_1369_ = !lean_is_exclusive(v_m_1322_);
if (v_isSharedCheck_1369_ == 0)
{
v___x_1328_ = v_m_1322_;
v_isShared_1329_ = v_isSharedCheck_1369_;
goto v_resetjp_1327_;
}
else
{
lean_inc(v_buckets_1326_);
lean_inc(v_size_1325_);
lean_dec(v_m_1322_);
v___x_1328_ = lean_box(0);
v_isShared_1329_ = v_isSharedCheck_1369_;
goto v_resetjp_1327_;
}
v_resetjp_1327_:
{
lean_object* v___x_1330_; uint64_t v___x_1331_; uint64_t v___x_1332_; uint64_t v___x_1333_; uint64_t v_fold_1334_; uint64_t v___x_1335_; uint64_t v___x_1336_; uint64_t v___x_1337_; size_t v___x_1338_; size_t v___x_1339_; size_t v___x_1340_; size_t v___x_1341_; size_t v___x_1342_; lean_object* v_bkt_1343_; uint8_t v___x_1344_; 
v___x_1330_ = lean_array_get_size(v_buckets_1326_);
v___x_1331_ = l_Lean_Expr_hash(v_a_1323_);
v___x_1332_ = 32ULL;
v___x_1333_ = lean_uint64_shift_right(v___x_1331_, v___x_1332_);
v_fold_1334_ = lean_uint64_xor(v___x_1331_, v___x_1333_);
v___x_1335_ = 16ULL;
v___x_1336_ = lean_uint64_shift_right(v_fold_1334_, v___x_1335_);
v___x_1337_ = lean_uint64_xor(v_fold_1334_, v___x_1336_);
v___x_1338_ = lean_uint64_to_usize(v___x_1337_);
v___x_1339_ = lean_usize_of_nat(v___x_1330_);
v___x_1340_ = ((size_t)1ULL);
v___x_1341_ = lean_usize_sub(v___x_1339_, v___x_1340_);
v___x_1342_ = lean_usize_land(v___x_1338_, v___x_1341_);
v_bkt_1343_ = lean_array_uget_borrowed(v_buckets_1326_, v___x_1342_);
v___x_1344_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___redArg(v_a_1323_, v_bkt_1343_);
if (v___x_1344_ == 0)
{
lean_object* v___x_1345_; lean_object* v_size_x27_1346_; lean_object* v___x_1347_; lean_object* v_buckets_x27_1348_; lean_object* v___x_1349_; lean_object* v___x_1350_; lean_object* v___x_1351_; lean_object* v___x_1352_; lean_object* v___x_1353_; uint8_t v___x_1354_; 
v___x_1345_ = lean_unsigned_to_nat(1u);
v_size_x27_1346_ = lean_nat_add(v_size_1325_, v___x_1345_);
lean_dec(v_size_1325_);
lean_inc(v_bkt_1343_);
v___x_1347_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v___x_1347_, 0, v_a_1323_);
lean_ctor_set(v___x_1347_, 1, v_b_1324_);
lean_ctor_set(v___x_1347_, 2, v_bkt_1343_);
v_buckets_x27_1348_ = lean_array_uset(v_buckets_1326_, v___x_1342_, v___x_1347_);
v___x_1349_ = lean_unsigned_to_nat(4u);
v___x_1350_ = lean_nat_mul(v_size_x27_1346_, v___x_1349_);
v___x_1351_ = lean_unsigned_to_nat(3u);
v___x_1352_ = lean_nat_div(v___x_1350_, v___x_1351_);
lean_dec(v___x_1350_);
v___x_1353_ = lean_array_get_size(v_buckets_x27_1348_);
v___x_1354_ = lean_nat_dec_le(v___x_1352_, v___x_1353_);
lean_dec(v___x_1352_);
if (v___x_1354_ == 0)
{
lean_object* v_val_1355_; lean_object* v___x_1357_; 
v_val_1355_ = l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1___redArg(v_buckets_x27_1348_);
if (v_isShared_1329_ == 0)
{
lean_ctor_set(v___x_1328_, 1, v_val_1355_);
lean_ctor_set(v___x_1328_, 0, v_size_x27_1346_);
v___x_1357_ = v___x_1328_;
goto v_reusejp_1356_;
}
else
{
lean_object* v_reuseFailAlloc_1358_; 
v_reuseFailAlloc_1358_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1358_, 0, v_size_x27_1346_);
lean_ctor_set(v_reuseFailAlloc_1358_, 1, v_val_1355_);
v___x_1357_ = v_reuseFailAlloc_1358_;
goto v_reusejp_1356_;
}
v_reusejp_1356_:
{
return v___x_1357_;
}
}
else
{
lean_object* v___x_1360_; 
if (v_isShared_1329_ == 0)
{
lean_ctor_set(v___x_1328_, 1, v_buckets_x27_1348_);
lean_ctor_set(v___x_1328_, 0, v_size_x27_1346_);
v___x_1360_ = v___x_1328_;
goto v_reusejp_1359_;
}
else
{
lean_object* v_reuseFailAlloc_1361_; 
v_reuseFailAlloc_1361_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1361_, 0, v_size_x27_1346_);
lean_ctor_set(v_reuseFailAlloc_1361_, 1, v_buckets_x27_1348_);
v___x_1360_ = v_reuseFailAlloc_1361_;
goto v_reusejp_1359_;
}
v_reusejp_1359_:
{
return v___x_1360_;
}
}
}
else
{
lean_object* v___x_1362_; lean_object* v_buckets_x27_1363_; lean_object* v___x_1364_; lean_object* v___x_1365_; lean_object* v___x_1367_; 
lean_inc(v_bkt_1343_);
v___x_1362_ = lean_box(0);
v_buckets_x27_1363_ = lean_array_uset(v_buckets_1326_, v___x_1342_, v___x_1362_);
v___x_1364_ = l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__2___redArg(v_a_1323_, v_b_1324_, v_bkt_1343_);
v___x_1365_ = lean_array_uset(v_buckets_x27_1363_, v___x_1342_, v___x_1364_);
if (v_isShared_1329_ == 0)
{
lean_ctor_set(v___x_1328_, 1, v___x_1365_);
v___x_1367_ = v___x_1328_;
goto v_reusejp_1366_;
}
else
{
lean_object* v_reuseFailAlloc_1368_; 
v_reuseFailAlloc_1368_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1368_, 0, v_size_1325_);
lean_ctor_set(v_reuseFailAlloc_1368_, 1, v___x_1365_);
v___x_1367_ = v_reuseFailAlloc_1368_;
goto v_reusejp_1366_;
}
v_reusejp_1366_:
{
return v___x_1367_;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___redArg(lean_object* v_as_1370_, size_t v_sz_1371_, size_t v_i_1372_, lean_object* v_b_1373_, lean_object* v___y_1374_){
_start:
{
uint8_t v___x_1376_; 
v___x_1376_ = lean_usize_dec_lt(v_i_1372_, v_sz_1371_);
if (v___x_1376_ == 0)
{
lean_object* v___x_1377_; 
v___x_1377_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1377_, 0, v_b_1373_);
return v___x_1377_;
}
else
{
lean_object* v_snd_1378_; lean_object* v_snd_1379_; lean_object* v_fst_1380_; lean_object* v___x_1382_; uint8_t v_isShared_1383_; uint8_t v_isSharedCheck_1452_; 
v_snd_1378_ = lean_ctor_get(v_b_1373_, 1);
lean_inc(v_snd_1378_);
v_snd_1379_ = lean_ctor_get(v_snd_1378_, 1);
lean_inc(v_snd_1379_);
v_fst_1380_ = lean_ctor_get(v_b_1373_, 0);
v_isSharedCheck_1452_ = !lean_is_exclusive(v_b_1373_);
if (v_isSharedCheck_1452_ == 0)
{
lean_object* v_unused_1453_; 
v_unused_1453_ = lean_ctor_get(v_b_1373_, 1);
lean_dec(v_unused_1453_);
v___x_1382_ = v_b_1373_;
v_isShared_1383_ = v_isSharedCheck_1452_;
goto v_resetjp_1381_;
}
else
{
lean_inc(v_fst_1380_);
lean_dec(v_b_1373_);
v___x_1382_ = lean_box(0);
v_isShared_1383_ = v_isSharedCheck_1452_;
goto v_resetjp_1381_;
}
v_resetjp_1381_:
{
lean_object* v_fst_1384_; lean_object* v___x_1386_; uint8_t v_isShared_1387_; uint8_t v_isSharedCheck_1450_; 
v_fst_1384_ = lean_ctor_get(v_snd_1378_, 0);
v_isSharedCheck_1450_ = !lean_is_exclusive(v_snd_1378_);
if (v_isSharedCheck_1450_ == 0)
{
lean_object* v_unused_1451_; 
v_unused_1451_ = lean_ctor_get(v_snd_1378_, 1);
lean_dec(v_unused_1451_);
v___x_1386_ = v_snd_1378_;
v_isShared_1387_ = v_isSharedCheck_1450_;
goto v_resetjp_1385_;
}
else
{
lean_inc(v_fst_1384_);
lean_dec(v_snd_1378_);
v___x_1386_ = lean_box(0);
v_isShared_1387_ = v_isSharedCheck_1450_;
goto v_resetjp_1385_;
}
v_resetjp_1385_:
{
lean_object* v_array_1388_; lean_object* v_start_1389_; lean_object* v_stop_1390_; uint8_t v___x_1391_; 
v_array_1388_ = lean_ctor_get(v_snd_1379_, 0);
v_start_1389_ = lean_ctor_get(v_snd_1379_, 1);
v_stop_1390_ = lean_ctor_get(v_snd_1379_, 2);
v___x_1391_ = lean_nat_dec_lt(v_start_1389_, v_stop_1390_);
if (v___x_1391_ == 0)
{
lean_object* v___x_1393_; 
if (v_isShared_1387_ == 0)
{
v___x_1393_ = v___x_1386_;
goto v_reusejp_1392_;
}
else
{
lean_object* v_reuseFailAlloc_1398_; 
v_reuseFailAlloc_1398_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1398_, 0, v_fst_1384_);
lean_ctor_set(v_reuseFailAlloc_1398_, 1, v_snd_1379_);
v___x_1393_ = v_reuseFailAlloc_1398_;
goto v_reusejp_1392_;
}
v_reusejp_1392_:
{
lean_object* v___x_1395_; 
if (v_isShared_1383_ == 0)
{
lean_ctor_set(v___x_1382_, 1, v___x_1393_);
v___x_1395_ = v___x_1382_;
goto v_reusejp_1394_;
}
else
{
lean_object* v_reuseFailAlloc_1397_; 
v_reuseFailAlloc_1397_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1397_, 0, v_fst_1380_);
lean_ctor_set(v_reuseFailAlloc_1397_, 1, v___x_1393_);
v___x_1395_ = v_reuseFailAlloc_1397_;
goto v_reusejp_1394_;
}
v_reusejp_1394_:
{
lean_object* v___x_1396_; 
v___x_1396_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1396_, 0, v___x_1395_);
return v___x_1396_;
}
}
}
else
{
lean_object* v___x_1400_; uint8_t v_isShared_1401_; uint8_t v_isSharedCheck_1446_; 
lean_inc(v_stop_1390_);
lean_inc(v_start_1389_);
lean_inc_ref(v_array_1388_);
v_isSharedCheck_1446_ = !lean_is_exclusive(v_snd_1379_);
if (v_isSharedCheck_1446_ == 0)
{
lean_object* v_unused_1447_; lean_object* v_unused_1448_; lean_object* v_unused_1449_; 
v_unused_1447_ = lean_ctor_get(v_snd_1379_, 2);
lean_dec(v_unused_1447_);
v_unused_1448_ = lean_ctor_get(v_snd_1379_, 1);
lean_dec(v_unused_1448_);
v_unused_1449_ = lean_ctor_get(v_snd_1379_, 0);
lean_dec(v_unused_1449_);
v___x_1400_ = v_snd_1379_;
v_isShared_1401_ = v_isSharedCheck_1446_;
goto v_resetjp_1399_;
}
else
{
lean_dec(v_snd_1379_);
v___x_1400_ = lean_box(0);
v_isShared_1401_ = v_isSharedCheck_1446_;
goto v_resetjp_1399_;
}
v_resetjp_1399_:
{
lean_object* v_array_1402_; lean_object* v_start_1403_; lean_object* v_stop_1404_; lean_object* v___x_1405_; lean_object* v___x_1406_; lean_object* v___x_1407_; lean_object* v___x_1409_; 
v_array_1402_ = lean_ctor_get(v_fst_1384_, 0);
v_start_1403_ = lean_ctor_get(v_fst_1384_, 1);
v_stop_1404_ = lean_ctor_get(v_fst_1384_, 2);
v___x_1405_ = lean_array_fget(v_array_1388_, v_start_1389_);
v___x_1406_ = lean_unsigned_to_nat(1u);
v___x_1407_ = lean_nat_add(v_start_1389_, v___x_1406_);
lean_dec(v_start_1389_);
if (v_isShared_1401_ == 0)
{
lean_ctor_set(v___x_1400_, 1, v___x_1407_);
v___x_1409_ = v___x_1400_;
goto v_reusejp_1408_;
}
else
{
lean_object* v_reuseFailAlloc_1445_; 
v_reuseFailAlloc_1445_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_1445_, 0, v_array_1388_);
lean_ctor_set(v_reuseFailAlloc_1445_, 1, v___x_1407_);
lean_ctor_set(v_reuseFailAlloc_1445_, 2, v_stop_1390_);
v___x_1409_ = v_reuseFailAlloc_1445_;
goto v_reusejp_1408_;
}
v_reusejp_1408_:
{
uint8_t v___x_1410_; 
v___x_1410_ = lean_nat_dec_lt(v_start_1403_, v_stop_1404_);
if (v___x_1410_ == 0)
{
lean_object* v___x_1412_; 
lean_dec(v___x_1405_);
if (v_isShared_1387_ == 0)
{
lean_ctor_set(v___x_1386_, 1, v___x_1409_);
v___x_1412_ = v___x_1386_;
goto v_reusejp_1411_;
}
else
{
lean_object* v_reuseFailAlloc_1417_; 
v_reuseFailAlloc_1417_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1417_, 0, v_fst_1384_);
lean_ctor_set(v_reuseFailAlloc_1417_, 1, v___x_1409_);
v___x_1412_ = v_reuseFailAlloc_1417_;
goto v_reusejp_1411_;
}
v_reusejp_1411_:
{
lean_object* v___x_1414_; 
if (v_isShared_1383_ == 0)
{
lean_ctor_set(v___x_1382_, 1, v___x_1412_);
v___x_1414_ = v___x_1382_;
goto v_reusejp_1413_;
}
else
{
lean_object* v_reuseFailAlloc_1416_; 
v_reuseFailAlloc_1416_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1416_, 0, v_fst_1380_);
lean_ctor_set(v_reuseFailAlloc_1416_, 1, v___x_1412_);
v___x_1414_ = v_reuseFailAlloc_1416_;
goto v_reusejp_1413_;
}
v_reusejp_1413_:
{
lean_object* v___x_1415_; 
v___x_1415_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1415_, 0, v___x_1414_);
return v___x_1415_;
}
}
}
else
{
lean_object* v___x_1419_; uint8_t v_isShared_1420_; uint8_t v_isSharedCheck_1441_; 
lean_inc(v_stop_1404_);
lean_inc(v_start_1403_);
lean_inc_ref(v_array_1402_);
v_isSharedCheck_1441_ = !lean_is_exclusive(v_fst_1384_);
if (v_isSharedCheck_1441_ == 0)
{
lean_object* v_unused_1442_; lean_object* v_unused_1443_; lean_object* v_unused_1444_; 
v_unused_1442_ = lean_ctor_get(v_fst_1384_, 2);
lean_dec(v_unused_1442_);
v_unused_1443_ = lean_ctor_get(v_fst_1384_, 1);
lean_dec(v_unused_1443_);
v_unused_1444_ = lean_ctor_get(v_fst_1384_, 0);
lean_dec(v_unused_1444_);
v___x_1419_ = v_fst_1384_;
v_isShared_1420_ = v_isSharedCheck_1441_;
goto v_resetjp_1418_;
}
else
{
lean_dec(v_fst_1384_);
v___x_1419_ = lean_box(0);
v_isShared_1420_ = v_isSharedCheck_1441_;
goto v_resetjp_1418_;
}
v_resetjp_1418_:
{
lean_object* v_sortInfo_1421_; lean_object* v___x_1422_; lean_object* v_a_1423_; lean_object* v___x_1424_; lean_object* v___x_1426_; 
v_sortInfo_1421_ = lean_ctor_get(v___y_1374_, 1);
v___x_1422_ = lean_array_fget(v_array_1402_, v_start_1403_);
v_a_1423_ = lean_array_uget_borrowed(v_as_1370_, v_i_1372_);
v___x_1424_ = lean_nat_add(v_start_1403_, v___x_1406_);
lean_dec(v_start_1403_);
if (v_isShared_1420_ == 0)
{
lean_ctor_set(v___x_1419_, 1, v___x_1424_);
v___x_1426_ = v___x_1419_;
goto v_reusejp_1425_;
}
else
{
lean_object* v_reuseFailAlloc_1440_; 
v_reuseFailAlloc_1440_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_1440_, 0, v_array_1402_);
lean_ctor_set(v_reuseFailAlloc_1440_, 1, v___x_1424_);
lean_ctor_set(v_reuseFailAlloc_1440_, 2, v_stop_1404_);
v___x_1426_ = v_reuseFailAlloc_1440_;
goto v_reusejp_1425_;
}
v_reusejp_1425_:
{
lean_object* v___x_1427_; lean_object* v___x_1428_; lean_object* v___x_1429_; lean_object* v___x_1430_; lean_object* v___x_1432_; 
v___x_1427_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_sortInfo_1421_, v___x_1422_);
lean_inc(v_a_1423_);
lean_inc(v___x_1405_);
v___x_1428_ = l_Lean_Meta_Tactic_BVDecide_EPR_BvSortInfo_mkMemProofOfGuard(v___x_1427_, v___x_1405_, v_a_1423_);
v___x_1429_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1429_, 0, v___x_1422_);
lean_ctor_set(v___x_1429_, 1, v___x_1428_);
v___x_1430_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0___redArg(v_fst_1380_, v___x_1405_, v___x_1429_);
if (v_isShared_1387_ == 0)
{
lean_ctor_set(v___x_1386_, 1, v___x_1409_);
lean_ctor_set(v___x_1386_, 0, v___x_1426_);
v___x_1432_ = v___x_1386_;
goto v_reusejp_1431_;
}
else
{
lean_object* v_reuseFailAlloc_1439_; 
v_reuseFailAlloc_1439_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1439_, 0, v___x_1426_);
lean_ctor_set(v_reuseFailAlloc_1439_, 1, v___x_1409_);
v___x_1432_ = v_reuseFailAlloc_1439_;
goto v_reusejp_1431_;
}
v_reusejp_1431_:
{
lean_object* v___x_1434_; 
if (v_isShared_1383_ == 0)
{
lean_ctor_set(v___x_1382_, 1, v___x_1432_);
lean_ctor_set(v___x_1382_, 0, v___x_1430_);
v___x_1434_ = v___x_1382_;
goto v_reusejp_1433_;
}
else
{
lean_object* v_reuseFailAlloc_1438_; 
v_reuseFailAlloc_1438_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1438_, 0, v___x_1430_);
lean_ctor_set(v_reuseFailAlloc_1438_, 1, v___x_1432_);
v___x_1434_ = v_reuseFailAlloc_1438_;
goto v_reusejp_1433_;
}
v_reusejp_1433_:
{
size_t v___x_1435_; size_t v___x_1436_; 
v___x_1435_ = ((size_t)1ULL);
v___x_1436_ = lean_usize_add(v_i_1372_, v___x_1435_);
v_i_1372_ = v___x_1436_;
v_b_1373_ = v___x_1434_;
goto _start;
}
}
}
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___redArg___boxed(lean_object* v_as_1454_, lean_object* v_sz_1455_, lean_object* v_i_1456_, lean_object* v_b_1457_, lean_object* v___y_1458_, lean_object* v___y_1459_){
_start:
{
size_t v_sz_boxed_1460_; size_t v_i_boxed_1461_; lean_object* v_res_1462_; 
v_sz_boxed_1460_ = lean_unbox_usize(v_sz_1455_);
lean_dec(v_sz_1455_);
v_i_boxed_1461_ = lean_unbox_usize(v_i_1456_);
lean_dec(v_i_1456_);
v_res_1462_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___redArg(v_as_1454_, v_sz_boxed_1460_, v_i_boxed_1461_, v_b_1457_, v___y_1458_);
lean_dec_ref(v___y_1458_);
lean_dec_ref(v_as_1454_);
return v_res_1462_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0(void){
_start:
{
lean_object* v___x_1463_; lean_object* v___x_1464_; lean_object* v___x_1465_; 
v___x_1463_ = lean_box(0);
v___x_1464_ = lean_unsigned_to_nat(16u);
v___x_1465_ = lean_mk_array(v___x_1464_, v___x_1463_);
return v___x_1465_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0(lean_object* v___x_1466_, lean_object* v_args_1467_, lean_object* v___x_1468_, lean_object* v___x_1469_, lean_object* v_value_1470_, lean_object* v_a_1471_, uint8_t v___x_1472_, lean_object* v_name_1473_, lean_object* v_source_1474_, lean_object* v_boundSorts_1475_, lean_object* v_guards_1476_, lean_object* v___y_1477_, lean_object* v___y_1478_, lean_object* v___y_1479_, lean_object* v___y_1480_, lean_object* v___y_1481_, lean_object* v___y_1482_, lean_object* v___y_1483_, lean_object* v___y_1484_){
_start:
{
lean_object* v___x_1486_; lean_object* v___x_1487_; lean_object* v___x_1488_; lean_object* v___x_1489_; lean_object* v___x_1490_; size_t v_sz_1491_; size_t v___x_1492_; lean_object* v___x_1493_; 
v___x_1486_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0);
lean_inc(v___x_1466_);
v___x_1487_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1487_, 0, v___x_1466_);
lean_ctor_set(v___x_1487_, 1, v___x_1486_);
lean_inc_ref(v_args_1467_);
v___x_1488_ = l_Array_toSubarray___redArg(v_args_1467_, v___x_1466_, v___x_1468_);
v___x_1489_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1489_, 0, v___x_1469_);
lean_ctor_set(v___x_1489_, 1, v___x_1488_);
v___x_1490_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1490_, 0, v___x_1487_);
lean_ctor_set(v___x_1490_, 1, v___x_1489_);
v_sz_1491_ = lean_array_size(v_guards_1476_);
v___x_1492_ = ((size_t)0ULL);
v___x_1493_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___redArg(v_guards_1476_, v_sz_1491_, v___x_1492_, v___x_1490_, v___y_1477_);
if (lean_obj_tag(v___x_1493_) == 0)
{
lean_object* v_a_1494_; lean_object* v_fst_1495_; lean_object* v_predInfo_1496_; lean_object* v_sortInfo_1497_; lean_object* v_sortMap_1498_; lean_object* v___x_1499_; lean_object* v___x_1500_; lean_object* v___x_1501_; 
v_a_1494_ = lean_ctor_get(v___x_1493_, 0);
lean_inc(v_a_1494_);
lean_dec_ref_known(v___x_1493_, 1);
v_fst_1495_ = lean_ctor_get(v_a_1494_, 0);
lean_inc(v_fst_1495_);
lean_dec(v_a_1494_);
v_predInfo_1496_ = lean_ctor_get(v___y_1477_, 0);
v_sortInfo_1497_ = lean_ctor_get(v___y_1477_, 1);
v_sortMap_1498_ = lean_ctor_get(v___y_1477_, 2);
v___x_1499_ = l_Lean_mkAppN(v_value_1470_, v_args_1467_);
lean_inc_ref(v_sortMap_1498_);
lean_inc_ref(v_sortInfo_1497_);
lean_inc_ref(v_predInfo_1496_);
v___x_1500_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_1500_, 0, v_predInfo_1496_);
lean_ctor_set(v___x_1500_, 1, v_sortInfo_1497_);
lean_ctor_set(v___x_1500_, 2, v_sortMap_1498_);
lean_ctor_set(v___x_1500_, 3, v_fst_1495_);
v___x_1501_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_translateProp(v_a_1471_, v___x_1499_, v___x_1500_, v___y_1478_, v___y_1479_, v___y_1480_, v___y_1481_, v___y_1482_, v___y_1483_, v___y_1484_);
lean_dec_ref_known(v___x_1500_, 4);
if (lean_obj_tag(v___x_1501_) == 0)
{
lean_object* v_a_1502_; lean_object* v_fst_1503_; lean_object* v_snd_1504_; lean_object* v___x_1506_; uint8_t v_isShared_1507_; uint8_t v_isSharedCheck_1542_; 
v_a_1502_ = lean_ctor_get(v___x_1501_, 0);
lean_inc(v_a_1502_);
lean_dec_ref_known(v___x_1501_, 1);
v_fst_1503_ = lean_ctor_get(v_a_1502_, 0);
v_snd_1504_ = lean_ctor_get(v_a_1502_, 1);
v_isSharedCheck_1542_ = !lean_is_exclusive(v_a_1502_);
if (v_isSharedCheck_1542_ == 0)
{
v___x_1506_ = v_a_1502_;
v_isShared_1507_ = v_isSharedCheck_1542_;
goto v_resetjp_1505_;
}
else
{
lean_inc(v_snd_1504_);
lean_inc(v_fst_1503_);
lean_dec(v_a_1502_);
v___x_1506_ = lean_box(0);
v_isShared_1507_ = v_isSharedCheck_1542_;
goto v_resetjp_1505_;
}
v_resetjp_1505_:
{
lean_object* v___x_1508_; lean_object* v___x_1509_; 
v___x_1508_ = l_Array_append___redArg(v_args_1467_, v_guards_1476_);
lean_inc_ref(v___x_1508_);
v___x_1509_ = l_Lean_Meta_Sym_mkForallFVarsS(v___x_1508_, v_fst_1503_, v___y_1479_, v___y_1480_, v___y_1481_, v___y_1482_, v___y_1483_, v___y_1484_);
if (lean_obj_tag(v___x_1509_) == 0)
{
lean_object* v_a_1510_; uint8_t v___x_1511_; uint8_t v___x_1512_; lean_object* v___x_1513_; 
v_a_1510_ = lean_ctor_get(v___x_1509_, 0);
lean_inc(v_a_1510_);
lean_dec_ref_known(v___x_1509_, 1);
v___x_1511_ = 0;
v___x_1512_ = 1;
v___x_1513_ = l_Lean_Meta_mkLambdaFVars(v___x_1508_, v_snd_1504_, v___x_1511_, v___x_1472_, v___x_1511_, v___x_1472_, v___x_1512_, v___y_1481_, v___y_1482_, v___y_1483_, v___y_1484_);
lean_dec_ref(v___x_1508_);
if (lean_obj_tag(v___x_1513_) == 0)
{
lean_object* v_a_1514_; lean_object* v___x_1516_; uint8_t v_isShared_1517_; uint8_t v_isSharedCheck_1525_; 
v_a_1514_ = lean_ctor_get(v___x_1513_, 0);
v_isSharedCheck_1525_ = !lean_is_exclusive(v___x_1513_);
if (v_isSharedCheck_1525_ == 0)
{
v___x_1516_ = v___x_1513_;
v_isShared_1517_ = v_isSharedCheck_1525_;
goto v_resetjp_1515_;
}
else
{
lean_inc(v_a_1514_);
lean_dec(v___x_1513_);
v___x_1516_ = lean_box(0);
v_isShared_1517_ = v_isSharedCheck_1525_;
goto v_resetjp_1515_;
}
v_resetjp_1515_:
{
lean_object* v___x_1518_; lean_object* v___x_1520_; 
v___x_1518_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_1518_, 0, v_name_1473_);
lean_ctor_set(v___x_1518_, 1, v_a_1510_);
lean_ctor_set(v___x_1518_, 2, v_a_1514_);
lean_ctor_set(v___x_1518_, 3, v_source_1474_);
if (v_isShared_1507_ == 0)
{
lean_ctor_set(v___x_1506_, 1, v_boundSorts_1475_);
lean_ctor_set(v___x_1506_, 0, v___x_1518_);
v___x_1520_ = v___x_1506_;
goto v_reusejp_1519_;
}
else
{
lean_object* v_reuseFailAlloc_1524_; 
v_reuseFailAlloc_1524_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1524_, 0, v___x_1518_);
lean_ctor_set(v_reuseFailAlloc_1524_, 1, v_boundSorts_1475_);
v___x_1520_ = v_reuseFailAlloc_1524_;
goto v_reusejp_1519_;
}
v_reusejp_1519_:
{
lean_object* v___x_1522_; 
if (v_isShared_1517_ == 0)
{
lean_ctor_set(v___x_1516_, 0, v___x_1520_);
v___x_1522_ = v___x_1516_;
goto v_reusejp_1521_;
}
else
{
lean_object* v_reuseFailAlloc_1523_; 
v_reuseFailAlloc_1523_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1523_, 0, v___x_1520_);
v___x_1522_ = v_reuseFailAlloc_1523_;
goto v_reusejp_1521_;
}
v_reusejp_1521_:
{
return v___x_1522_;
}
}
}
}
else
{
lean_object* v_a_1526_; lean_object* v___x_1528_; uint8_t v_isShared_1529_; uint8_t v_isSharedCheck_1533_; 
lean_dec(v_a_1510_);
lean_del_object(v___x_1506_);
lean_dec_ref(v_boundSorts_1475_);
lean_dec(v_source_1474_);
lean_dec(v_name_1473_);
v_a_1526_ = lean_ctor_get(v___x_1513_, 0);
v_isSharedCheck_1533_ = !lean_is_exclusive(v___x_1513_);
if (v_isSharedCheck_1533_ == 0)
{
v___x_1528_ = v___x_1513_;
v_isShared_1529_ = v_isSharedCheck_1533_;
goto v_resetjp_1527_;
}
else
{
lean_inc(v_a_1526_);
lean_dec(v___x_1513_);
v___x_1528_ = lean_box(0);
v_isShared_1529_ = v_isSharedCheck_1533_;
goto v_resetjp_1527_;
}
v_resetjp_1527_:
{
lean_object* v___x_1531_; 
if (v_isShared_1529_ == 0)
{
v___x_1531_ = v___x_1528_;
goto v_reusejp_1530_;
}
else
{
lean_object* v_reuseFailAlloc_1532_; 
v_reuseFailAlloc_1532_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1532_, 0, v_a_1526_);
v___x_1531_ = v_reuseFailAlloc_1532_;
goto v_reusejp_1530_;
}
v_reusejp_1530_:
{
return v___x_1531_;
}
}
}
}
else
{
lean_object* v_a_1534_; lean_object* v___x_1536_; uint8_t v_isShared_1537_; uint8_t v_isSharedCheck_1541_; 
lean_dec_ref(v___x_1508_);
lean_del_object(v___x_1506_);
lean_dec(v_snd_1504_);
lean_dec_ref(v_boundSorts_1475_);
lean_dec(v_source_1474_);
lean_dec(v_name_1473_);
v_a_1534_ = lean_ctor_get(v___x_1509_, 0);
v_isSharedCheck_1541_ = !lean_is_exclusive(v___x_1509_);
if (v_isSharedCheck_1541_ == 0)
{
v___x_1536_ = v___x_1509_;
v_isShared_1537_ = v_isSharedCheck_1541_;
goto v_resetjp_1535_;
}
else
{
lean_inc(v_a_1534_);
lean_dec(v___x_1509_);
v___x_1536_ = lean_box(0);
v_isShared_1537_ = v_isSharedCheck_1541_;
goto v_resetjp_1535_;
}
v_resetjp_1535_:
{
lean_object* v___x_1539_; 
if (v_isShared_1537_ == 0)
{
v___x_1539_ = v___x_1536_;
goto v_reusejp_1538_;
}
else
{
lean_object* v_reuseFailAlloc_1540_; 
v_reuseFailAlloc_1540_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1540_, 0, v_a_1534_);
v___x_1539_ = v_reuseFailAlloc_1540_;
goto v_reusejp_1538_;
}
v_reusejp_1538_:
{
return v___x_1539_;
}
}
}
}
}
else
{
lean_object* v_a_1543_; lean_object* v___x_1545_; uint8_t v_isShared_1546_; uint8_t v_isSharedCheck_1550_; 
lean_dec_ref(v_boundSorts_1475_);
lean_dec(v_source_1474_);
lean_dec(v_name_1473_);
lean_dec_ref(v_args_1467_);
v_a_1543_ = lean_ctor_get(v___x_1501_, 0);
v_isSharedCheck_1550_ = !lean_is_exclusive(v___x_1501_);
if (v_isSharedCheck_1550_ == 0)
{
v___x_1545_ = v___x_1501_;
v_isShared_1546_ = v_isSharedCheck_1550_;
goto v_resetjp_1544_;
}
else
{
lean_inc(v_a_1543_);
lean_dec(v___x_1501_);
v___x_1545_ = lean_box(0);
v_isShared_1546_ = v_isSharedCheck_1550_;
goto v_resetjp_1544_;
}
v_resetjp_1544_:
{
lean_object* v___x_1548_; 
if (v_isShared_1546_ == 0)
{
v___x_1548_ = v___x_1545_;
goto v_reusejp_1547_;
}
else
{
lean_object* v_reuseFailAlloc_1549_; 
v_reuseFailAlloc_1549_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1549_, 0, v_a_1543_);
v___x_1548_ = v_reuseFailAlloc_1549_;
goto v_reusejp_1547_;
}
v_reusejp_1547_:
{
return v___x_1548_;
}
}
}
}
else
{
lean_object* v_a_1551_; lean_object* v___x_1553_; uint8_t v_isShared_1554_; uint8_t v_isSharedCheck_1558_; 
lean_dec_ref(v_boundSorts_1475_);
lean_dec(v_source_1474_);
lean_dec(v_name_1473_);
lean_dec_ref(v_a_1471_);
lean_dec_ref(v_value_1470_);
lean_dec_ref(v_args_1467_);
v_a_1551_ = lean_ctor_get(v___x_1493_, 0);
v_isSharedCheck_1558_ = !lean_is_exclusive(v___x_1493_);
if (v_isSharedCheck_1558_ == 0)
{
v___x_1553_ = v___x_1493_;
v_isShared_1554_ = v_isSharedCheck_1558_;
goto v_resetjp_1552_;
}
else
{
lean_inc(v_a_1551_);
lean_dec(v___x_1493_);
v___x_1553_ = lean_box(0);
v_isShared_1554_ = v_isSharedCheck_1558_;
goto v_resetjp_1552_;
}
v_resetjp_1552_:
{
lean_object* v___x_1556_; 
if (v_isShared_1554_ == 0)
{
v___x_1556_ = v___x_1553_;
goto v_reusejp_1555_;
}
else
{
lean_object* v_reuseFailAlloc_1557_; 
v_reuseFailAlloc_1557_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1557_, 0, v_a_1551_);
v___x_1556_ = v_reuseFailAlloc_1557_;
goto v_reusejp_1555_;
}
v_reusejp_1555_:
{
return v___x_1556_;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___boxed(lean_object** _args){
lean_object* v___x_1559_ = _args[0];
lean_object* v_args_1560_ = _args[1];
lean_object* v___x_1561_ = _args[2];
lean_object* v___x_1562_ = _args[3];
lean_object* v_value_1563_ = _args[4];
lean_object* v_a_1564_ = _args[5];
lean_object* v___x_1565_ = _args[6];
lean_object* v_name_1566_ = _args[7];
lean_object* v_source_1567_ = _args[8];
lean_object* v_boundSorts_1568_ = _args[9];
lean_object* v_guards_1569_ = _args[10];
lean_object* v___y_1570_ = _args[11];
lean_object* v___y_1571_ = _args[12];
lean_object* v___y_1572_ = _args[13];
lean_object* v___y_1573_ = _args[14];
lean_object* v___y_1574_ = _args[15];
lean_object* v___y_1575_ = _args[16];
lean_object* v___y_1576_ = _args[17];
lean_object* v___y_1577_ = _args[18];
lean_object* v___y_1578_ = _args[19];
_start:
{
uint8_t v___x_20847__boxed_1579_; lean_object* v_res_1580_; 
v___x_20847__boxed_1579_ = lean_unbox(v___x_1565_);
v_res_1580_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0(v___x_1559_, v_args_1560_, v___x_1561_, v___x_1562_, v_value_1563_, v_a_1564_, v___x_20847__boxed_1579_, v_name_1566_, v_source_1567_, v_boundSorts_1568_, v_guards_1569_, v___y_1570_, v___y_1571_, v___y_1572_, v___y_1573_, v___y_1574_, v___y_1575_, v___y_1576_, v___y_1577_);
lean_dec(v___y_1577_);
lean_dec_ref(v___y_1576_);
lean_dec(v___y_1575_);
lean_dec_ref(v___y_1574_);
lean_dec(v___y_1573_);
lean_dec_ref(v___y_1572_);
lean_dec(v___y_1571_);
lean_dec_ref(v___y_1570_);
lean_dec_ref(v_guards_1569_);
return v_res_1580_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__11(size_t v_sz_1581_, size_t v_i_1582_, lean_object* v_bs_1583_){
_start:
{
uint8_t v___x_1584_; 
v___x_1584_ = lean_usize_dec_lt(v_i_1582_, v_sz_1581_);
if (v___x_1584_ == 0)
{
return v_bs_1583_;
}
else
{
lean_object* v_v_1585_; lean_object* v_fst_1586_; lean_object* v_snd_1587_; lean_object* v___x_1589_; uint8_t v_isShared_1590_; uint8_t v_isSharedCheck_1603_; 
v_v_1585_ = lean_array_uget(v_bs_1583_, v_i_1582_);
v_fst_1586_ = lean_ctor_get(v_v_1585_, 0);
v_snd_1587_ = lean_ctor_get(v_v_1585_, 1);
v_isSharedCheck_1603_ = !lean_is_exclusive(v_v_1585_);
if (v_isSharedCheck_1603_ == 0)
{
v___x_1589_ = v_v_1585_;
v_isShared_1590_ = v_isSharedCheck_1603_;
goto v_resetjp_1588_;
}
else
{
lean_inc(v_snd_1587_);
lean_inc(v_fst_1586_);
lean_dec(v_v_1585_);
v___x_1589_ = lean_box(0);
v_isShared_1590_ = v_isSharedCheck_1603_;
goto v_resetjp_1588_;
}
v_resetjp_1588_:
{
lean_object* v___x_1591_; lean_object* v_bs_x27_1592_; uint8_t v___x_1593_; lean_object* v___x_1594_; lean_object* v___x_1596_; 
v___x_1591_ = lean_unsigned_to_nat(0u);
v_bs_x27_1592_ = lean_array_uset(v_bs_1583_, v_i_1582_, v___x_1591_);
v___x_1593_ = 0;
v___x_1594_ = lean_box(v___x_1593_);
if (v_isShared_1590_ == 0)
{
lean_ctor_set(v___x_1589_, 0, v___x_1594_);
v___x_1596_ = v___x_1589_;
goto v_reusejp_1595_;
}
else
{
lean_object* v_reuseFailAlloc_1602_; 
v_reuseFailAlloc_1602_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1602_, 0, v___x_1594_);
lean_ctor_set(v_reuseFailAlloc_1602_, 1, v_snd_1587_);
v___x_1596_ = v_reuseFailAlloc_1602_;
goto v_reusejp_1595_;
}
v_reusejp_1595_:
{
lean_object* v___x_1597_; size_t v___x_1598_; size_t v___x_1599_; lean_object* v___x_1600_; 
v___x_1597_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1597_, 0, v_fst_1586_);
lean_ctor_set(v___x_1597_, 1, v___x_1596_);
v___x_1598_ = ((size_t)1ULL);
v___x_1599_ = lean_usize_add(v_i_1582_, v___x_1598_);
v___x_1600_ = lean_array_uset(v_bs_x27_1592_, v_i_1582_, v___x_1597_);
v_i_1582_ = v___x_1599_;
v_bs_1583_ = v___x_1600_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__11___boxed(lean_object* v_sz_1604_, lean_object* v_i_1605_, lean_object* v_bs_1606_){
_start:
{
size_t v_sz_boxed_1607_; size_t v_i_boxed_1608_; lean_object* v_res_1609_; 
v_sz_boxed_1607_ = lean_unbox_usize(v_sz_1604_);
lean_dec(v_sz_1604_);
v_i_boxed_1608_ = lean_unbox_usize(v_i_1605_);
lean_dec(v_i_1605_);
v_res_1609_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__11(v_sz_boxed_1607_, v_i_boxed_1608_, v_bs_1606_);
return v_res_1609_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___lam__0(lean_object* v_k_1610_, lean_object* v___y_1611_, lean_object* v___y_1612_, lean_object* v___y_1613_, lean_object* v___y_1614_, lean_object* v_b_1615_, lean_object* v___y_1616_, lean_object* v___y_1617_, lean_object* v___y_1618_, lean_object* v___y_1619_){
_start:
{
lean_object* v___x_1621_; 
lean_inc(v___y_1619_);
lean_inc_ref(v___y_1618_);
lean_inc(v___y_1617_);
lean_inc_ref(v___y_1616_);
lean_inc(v___y_1614_);
lean_inc_ref(v___y_1613_);
lean_inc(v___y_1612_);
lean_inc_ref(v___y_1611_);
v___x_1621_ = lean_apply_10(v_k_1610_, v_b_1615_, v___y_1611_, v___y_1612_, v___y_1613_, v___y_1614_, v___y_1616_, v___y_1617_, v___y_1618_, v___y_1619_, lean_box(0));
return v___x_1621_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___lam__0___boxed(lean_object* v_k_1622_, lean_object* v___y_1623_, lean_object* v___y_1624_, lean_object* v___y_1625_, lean_object* v___y_1626_, lean_object* v_b_1627_, lean_object* v___y_1628_, lean_object* v___y_1629_, lean_object* v___y_1630_, lean_object* v___y_1631_, lean_object* v___y_1632_){
_start:
{
lean_object* v_res_1633_; 
v_res_1633_ = l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___lam__0(v_k_1622_, v___y_1623_, v___y_1624_, v___y_1625_, v___y_1626_, v_b_1627_, v___y_1628_, v___y_1629_, v___y_1630_, v___y_1631_);
lean_dec(v___y_1631_);
lean_dec_ref(v___y_1630_);
lean_dec(v___y_1629_);
lean_dec_ref(v___y_1628_);
lean_dec(v___y_1626_);
lean_dec_ref(v___y_1625_);
lean_dec(v___y_1624_);
lean_dec_ref(v___y_1623_);
return v_res_1633_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg(lean_object* v_name_1634_, uint8_t v_bi_1635_, lean_object* v_type_1636_, lean_object* v_k_1637_, uint8_t v_kind_1638_, lean_object* v___y_1639_, lean_object* v___y_1640_, lean_object* v___y_1641_, lean_object* v___y_1642_, lean_object* v___y_1643_, lean_object* v___y_1644_, lean_object* v___y_1645_, lean_object* v___y_1646_){
_start:
{
lean_object* v___f_1648_; lean_object* v___x_1649_; 
lean_inc(v___y_1642_);
lean_inc_ref(v___y_1641_);
lean_inc(v___y_1640_);
lean_inc_ref(v___y_1639_);
v___f_1648_ = lean_alloc_closure((void*)(l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___lam__0___boxed), 11, 5);
lean_closure_set(v___f_1648_, 0, v_k_1637_);
lean_closure_set(v___f_1648_, 1, v___y_1639_);
lean_closure_set(v___f_1648_, 2, v___y_1640_);
lean_closure_set(v___f_1648_, 3, v___y_1641_);
lean_closure_set(v___f_1648_, 4, v___y_1642_);
v___x_1649_ = l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDeclImp(lean_box(0), v_name_1634_, v_bi_1635_, v_type_1636_, v___f_1648_, v_kind_1638_, v___y_1643_, v___y_1644_, v___y_1645_, v___y_1646_);
if (lean_obj_tag(v___x_1649_) == 0)
{
return v___x_1649_;
}
else
{
lean_object* v_a_1650_; lean_object* v___x_1652_; uint8_t v_isShared_1653_; uint8_t v_isSharedCheck_1657_; 
v_a_1650_ = lean_ctor_get(v___x_1649_, 0);
v_isSharedCheck_1657_ = !lean_is_exclusive(v___x_1649_);
if (v_isSharedCheck_1657_ == 0)
{
v___x_1652_ = v___x_1649_;
v_isShared_1653_ = v_isSharedCheck_1657_;
goto v_resetjp_1651_;
}
else
{
lean_inc(v_a_1650_);
lean_dec(v___x_1649_);
v___x_1652_ = lean_box(0);
v_isShared_1653_ = v_isSharedCheck_1657_;
goto v_resetjp_1651_;
}
v_resetjp_1651_:
{
lean_object* v___x_1655_; 
if (v_isShared_1653_ == 0)
{
v___x_1655_ = v___x_1652_;
goto v_reusejp_1654_;
}
else
{
lean_object* v_reuseFailAlloc_1656_; 
v_reuseFailAlloc_1656_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1656_, 0, v_a_1650_);
v___x_1655_ = v_reuseFailAlloc_1656_;
goto v_reusejp_1654_;
}
v_reusejp_1654_:
{
return v___x_1655_;
}
}
}
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg___boxed(lean_object* v_name_1658_, lean_object* v_bi_1659_, lean_object* v_type_1660_, lean_object* v_k_1661_, lean_object* v_kind_1662_, lean_object* v___y_1663_, lean_object* v___y_1664_, lean_object* v___y_1665_, lean_object* v___y_1666_, lean_object* v___y_1667_, lean_object* v___y_1668_, lean_object* v___y_1669_, lean_object* v___y_1670_, lean_object* v___y_1671_){
_start:
{
uint8_t v_bi_boxed_1672_; uint8_t v_kind_boxed_1673_; lean_object* v_res_1674_; 
v_bi_boxed_1672_ = lean_unbox(v_bi_1659_);
v_kind_boxed_1673_ = lean_unbox(v_kind_1662_);
v_res_1674_ = l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg(v_name_1658_, v_bi_boxed_1672_, v_type_1660_, v_k_1661_, v_kind_boxed_1673_, v___y_1663_, v___y_1664_, v___y_1665_, v___y_1666_, v___y_1667_, v___y_1668_, v___y_1669_, v___y_1670_);
lean_dec(v___y_1670_);
lean_dec_ref(v___y_1669_);
lean_dec(v___y_1668_);
lean_dec_ref(v___y_1667_);
lean_dec(v___y_1666_);
lean_dec_ref(v___y_1665_);
lean_dec(v___y_1664_);
lean_dec_ref(v___y_1663_);
return v_res_1674_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__0(lean_object* v___x_1675_, lean_object* v___x_1676_, lean_object* v_a_1677_, lean_object* v___y_1678_, lean_object* v___y_1679_, lean_object* v___y_1680_, lean_object* v___y_1681_, lean_object* v___y_1682_, lean_object* v___y_1683_, lean_object* v___y_1684_, lean_object* v___y_1685_){
_start:
{
lean_object* v___x_20217__overap_1687_; lean_object* v___x_1688_; 
v___x_20217__overap_1687_ = l_instInhabitedOfMonad___redArg(v___x_1675_, v___x_1676_);
lean_inc(v___y_1685_);
lean_inc_ref(v___y_1684_);
lean_inc(v___y_1683_);
lean_inc_ref(v___y_1682_);
lean_inc(v___y_1681_);
lean_inc_ref(v___y_1680_);
lean_inc(v___y_1679_);
lean_inc_ref(v___y_1678_);
v___x_1688_ = lean_apply_9(v___x_20217__overap_1687_, v___y_1678_, v___y_1679_, v___y_1680_, v___y_1681_, v___y_1682_, v___y_1683_, v___y_1684_, v___y_1685_, lean_box(0));
return v___x_1688_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__0___boxed(lean_object* v___x_1689_, lean_object* v___x_1690_, lean_object* v_a_1691_, lean_object* v___y_1692_, lean_object* v___y_1693_, lean_object* v___y_1694_, lean_object* v___y_1695_, lean_object* v___y_1696_, lean_object* v___y_1697_, lean_object* v___y_1698_, lean_object* v___y_1699_, lean_object* v___y_1700_){
_start:
{
lean_object* v_res_1701_; 
v_res_1701_ = l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__0(v___x_1689_, v___x_1690_, v_a_1691_, v___y_1692_, v___y_1693_, v___y_1694_, v___y_1695_, v___y_1696_, v___y_1697_, v___y_1698_, v___y_1699_);
lean_dec(v___y_1699_);
lean_dec_ref(v___y_1698_);
lean_dec(v___y_1697_);
lean_dec_ref(v___y_1696_);
lean_dec(v___y_1695_);
lean_dec_ref(v___y_1694_);
lean_dec(v___y_1693_);
lean_dec_ref(v___y_1692_);
lean_dec_ref(v_a_1691_);
return v_res_1701_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__1___boxed(lean_object* v_acc_1702_, lean_object* v_declInfos_1703_, lean_object* v_k_1704_, lean_object* v_kind_1705_, lean_object* v_x_1706_, lean_object* v___y_1707_, lean_object* v___y_1708_, lean_object* v___y_1709_, lean_object* v___y_1710_, lean_object* v___y_1711_, lean_object* v___y_1712_, lean_object* v___y_1713_, lean_object* v___y_1714_, lean_object* v___y_1715_){
_start:
{
uint8_t v_kind_boxed_1716_; lean_object* v_res_1717_; 
v_kind_boxed_1716_ = lean_unbox(v_kind_1705_);
v_res_1717_ = l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__1(v_acc_1702_, v_declInfos_1703_, v_k_1704_, v_kind_boxed_1716_, v_x_1706_, v___y_1707_, v___y_1708_, v___y_1709_, v___y_1710_, v___y_1711_, v___y_1712_, v___y_1713_, v___y_1714_);
lean_dec(v___y_1714_);
lean_dec_ref(v___y_1713_);
lean_dec(v___y_1712_);
lean_dec_ref(v___y_1711_);
lean_dec(v___y_1710_);
lean_dec_ref(v___y_1709_);
lean_dec(v___y_1708_);
lean_dec_ref(v___y_1707_);
return v_res_1717_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14(lean_object* v_declInfos_1718_, lean_object* v_k_1719_, uint8_t v_kind_1720_, lean_object* v_acc_1721_, lean_object* v___y_1722_, lean_object* v___y_1723_, lean_object* v___y_1724_, lean_object* v___y_1725_, lean_object* v___y_1726_, lean_object* v___y_1727_, lean_object* v___y_1728_, lean_object* v___y_1729_){
_start:
{
lean_object* v___x_1731_; lean_object* v___x_1732_; lean_object* v_toApplicative_1733_; lean_object* v___x_1735_; uint8_t v_isShared_1736_; uint8_t v_isSharedCheck_1825_; 
v___x_1731_ = lean_obj_once(&l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0, &l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0_once, _init_l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__0);
v___x_1732_ = l_StateRefT_x27_instMonad___redArg(v___x_1731_);
v_toApplicative_1733_ = lean_ctor_get(v___x_1732_, 0);
v_isSharedCheck_1825_ = !lean_is_exclusive(v___x_1732_);
if (v_isSharedCheck_1825_ == 0)
{
lean_object* v_unused_1826_; 
v_unused_1826_ = lean_ctor_get(v___x_1732_, 1);
lean_dec(v_unused_1826_);
v___x_1735_ = v___x_1732_;
v_isShared_1736_ = v_isSharedCheck_1825_;
goto v_resetjp_1734_;
}
else
{
lean_inc(v_toApplicative_1733_);
lean_dec(v___x_1732_);
v___x_1735_ = lean_box(0);
v_isShared_1736_ = v_isSharedCheck_1825_;
goto v_resetjp_1734_;
}
v_resetjp_1734_:
{
lean_object* v_toFunctor_1737_; lean_object* v_toSeq_1738_; lean_object* v_toSeqLeft_1739_; lean_object* v_toSeqRight_1740_; lean_object* v___x_1742_; uint8_t v_isShared_1743_; uint8_t v_isSharedCheck_1823_; 
v_toFunctor_1737_ = lean_ctor_get(v_toApplicative_1733_, 0);
v_toSeq_1738_ = lean_ctor_get(v_toApplicative_1733_, 2);
v_toSeqLeft_1739_ = lean_ctor_get(v_toApplicative_1733_, 3);
v_toSeqRight_1740_ = lean_ctor_get(v_toApplicative_1733_, 4);
v_isSharedCheck_1823_ = !lean_is_exclusive(v_toApplicative_1733_);
if (v_isSharedCheck_1823_ == 0)
{
lean_object* v_unused_1824_; 
v_unused_1824_ = lean_ctor_get(v_toApplicative_1733_, 1);
lean_dec(v_unused_1824_);
v___x_1742_ = v_toApplicative_1733_;
v_isShared_1743_ = v_isSharedCheck_1823_;
goto v_resetjp_1741_;
}
else
{
lean_inc(v_toSeqRight_1740_);
lean_inc(v_toSeqLeft_1739_);
lean_inc(v_toSeq_1738_);
lean_inc(v_toFunctor_1737_);
lean_dec(v_toApplicative_1733_);
v___x_1742_ = lean_box(0);
v_isShared_1743_ = v_isSharedCheck_1823_;
goto v_resetjp_1741_;
}
v_resetjp_1741_:
{
lean_object* v___f_1744_; lean_object* v___f_1745_; lean_object* v___f_1746_; lean_object* v___f_1747_; lean_object* v___x_1748_; lean_object* v___f_1749_; lean_object* v___f_1750_; lean_object* v___f_1751_; lean_object* v___x_1753_; 
v___f_1744_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__1));
v___f_1745_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__2));
lean_inc_ref(v_toFunctor_1737_);
v___f_1746_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__0), 6, 1);
lean_closure_set(v___f_1746_, 0, v_toFunctor_1737_);
v___f_1747_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1747_, 0, v_toFunctor_1737_);
v___x_1748_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1748_, 0, v___f_1746_);
lean_ctor_set(v___x_1748_, 1, v___f_1747_);
v___f_1749_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1749_, 0, v_toSeqRight_1740_);
v___f_1750_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__3), 6, 1);
lean_closure_set(v___f_1750_, 0, v_toSeqLeft_1739_);
v___f_1751_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__4), 6, 1);
lean_closure_set(v___f_1751_, 0, v_toSeq_1738_);
if (v_isShared_1743_ == 0)
{
lean_ctor_set(v___x_1742_, 4, v___f_1749_);
lean_ctor_set(v___x_1742_, 3, v___f_1750_);
lean_ctor_set(v___x_1742_, 2, v___f_1751_);
lean_ctor_set(v___x_1742_, 1, v___f_1744_);
lean_ctor_set(v___x_1742_, 0, v___x_1748_);
v___x_1753_ = v___x_1742_;
goto v_reusejp_1752_;
}
else
{
lean_object* v_reuseFailAlloc_1822_; 
v_reuseFailAlloc_1822_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v_reuseFailAlloc_1822_, 0, v___x_1748_);
lean_ctor_set(v_reuseFailAlloc_1822_, 1, v___f_1744_);
lean_ctor_set(v_reuseFailAlloc_1822_, 2, v___f_1751_);
lean_ctor_set(v_reuseFailAlloc_1822_, 3, v___f_1750_);
lean_ctor_set(v_reuseFailAlloc_1822_, 4, v___f_1749_);
v___x_1753_ = v_reuseFailAlloc_1822_;
goto v_reusejp_1752_;
}
v_reusejp_1752_:
{
lean_object* v___x_1755_; 
if (v_isShared_1736_ == 0)
{
lean_ctor_set(v___x_1735_, 1, v___f_1745_);
lean_ctor_set(v___x_1735_, 0, v___x_1753_);
v___x_1755_ = v___x_1735_;
goto v_reusejp_1754_;
}
else
{
lean_object* v_reuseFailAlloc_1821_; 
v_reuseFailAlloc_1821_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1821_, 0, v___x_1753_);
lean_ctor_set(v_reuseFailAlloc_1821_, 1, v___f_1745_);
v___x_1755_ = v_reuseFailAlloc_1821_;
goto v_reusejp_1754_;
}
v_reusejp_1754_:
{
lean_object* v___x_1756_; lean_object* v_toApplicative_1757_; lean_object* v___x_1759_; uint8_t v_isShared_1760_; uint8_t v_isSharedCheck_1819_; 
v___x_1756_ = l_StateRefT_x27_instMonad___redArg(v___x_1755_);
v_toApplicative_1757_ = lean_ctor_get(v___x_1756_, 0);
v_isSharedCheck_1819_ = !lean_is_exclusive(v___x_1756_);
if (v_isSharedCheck_1819_ == 0)
{
lean_object* v_unused_1820_; 
v_unused_1820_ = lean_ctor_get(v___x_1756_, 1);
lean_dec(v_unused_1820_);
v___x_1759_ = v___x_1756_;
v_isShared_1760_ = v_isSharedCheck_1819_;
goto v_resetjp_1758_;
}
else
{
lean_inc(v_toApplicative_1757_);
lean_dec(v___x_1756_);
v___x_1759_ = lean_box(0);
v_isShared_1760_ = v_isSharedCheck_1819_;
goto v_resetjp_1758_;
}
v_resetjp_1758_:
{
lean_object* v_toFunctor_1761_; lean_object* v_toSeq_1762_; lean_object* v_toSeqLeft_1763_; lean_object* v_toSeqRight_1764_; lean_object* v___x_1766_; uint8_t v_isShared_1767_; uint8_t v_isSharedCheck_1817_; 
v_toFunctor_1761_ = lean_ctor_get(v_toApplicative_1757_, 0);
v_toSeq_1762_ = lean_ctor_get(v_toApplicative_1757_, 2);
v_toSeqLeft_1763_ = lean_ctor_get(v_toApplicative_1757_, 3);
v_toSeqRight_1764_ = lean_ctor_get(v_toApplicative_1757_, 4);
v_isSharedCheck_1817_ = !lean_is_exclusive(v_toApplicative_1757_);
if (v_isSharedCheck_1817_ == 0)
{
lean_object* v_unused_1818_; 
v_unused_1818_ = lean_ctor_get(v_toApplicative_1757_, 1);
lean_dec(v_unused_1818_);
v___x_1766_ = v_toApplicative_1757_;
v_isShared_1767_ = v_isSharedCheck_1817_;
goto v_resetjp_1765_;
}
else
{
lean_inc(v_toSeqRight_1764_);
lean_inc(v_toSeqLeft_1763_);
lean_inc(v_toSeq_1762_);
lean_inc(v_toFunctor_1761_);
lean_dec(v_toApplicative_1757_);
v___x_1766_ = lean_box(0);
v_isShared_1767_ = v_isSharedCheck_1817_;
goto v_resetjp_1765_;
}
v_resetjp_1765_:
{
lean_object* v___f_1768_; lean_object* v___f_1769_; lean_object* v___f_1770_; lean_object* v___f_1771_; lean_object* v___x_1772_; lean_object* v___f_1773_; lean_object* v___f_1774_; lean_object* v___f_1775_; lean_object* v___x_1777_; 
v___f_1768_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__3));
v___f_1769_ = ((lean_object*)(l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1___closed__4));
lean_inc_ref(v_toFunctor_1761_);
v___f_1770_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__0), 6, 1);
lean_closure_set(v___f_1770_, 0, v_toFunctor_1761_);
v___f_1771_ = lean_alloc_closure((void*)(l_ReaderT_instFunctorOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1771_, 0, v_toFunctor_1761_);
v___x_1772_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1772_, 0, v___f_1770_);
lean_ctor_set(v___x_1772_, 1, v___f_1771_);
v___f_1773_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__1), 6, 1);
lean_closure_set(v___f_1773_, 0, v_toSeqRight_1764_);
v___f_1774_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__3), 6, 1);
lean_closure_set(v___f_1774_, 0, v_toSeqLeft_1763_);
v___f_1775_ = lean_alloc_closure((void*)(l_ReaderT_instApplicativeOfMonad___redArg___lam__4), 6, 1);
lean_closure_set(v___f_1775_, 0, v_toSeq_1762_);
if (v_isShared_1767_ == 0)
{
lean_ctor_set(v___x_1766_, 4, v___f_1773_);
lean_ctor_set(v___x_1766_, 3, v___f_1774_);
lean_ctor_set(v___x_1766_, 2, v___f_1775_);
lean_ctor_set(v___x_1766_, 1, v___f_1768_);
lean_ctor_set(v___x_1766_, 0, v___x_1772_);
v___x_1777_ = v___x_1766_;
goto v_reusejp_1776_;
}
else
{
lean_object* v_reuseFailAlloc_1816_; 
v_reuseFailAlloc_1816_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v_reuseFailAlloc_1816_, 0, v___x_1772_);
lean_ctor_set(v_reuseFailAlloc_1816_, 1, v___f_1768_);
lean_ctor_set(v_reuseFailAlloc_1816_, 2, v___f_1775_);
lean_ctor_set(v_reuseFailAlloc_1816_, 3, v___f_1774_);
lean_ctor_set(v_reuseFailAlloc_1816_, 4, v___f_1773_);
v___x_1777_ = v_reuseFailAlloc_1816_;
goto v_reusejp_1776_;
}
v_reusejp_1776_:
{
lean_object* v___x_1779_; 
if (v_isShared_1760_ == 0)
{
lean_ctor_set(v___x_1759_, 1, v___f_1769_);
lean_ctor_set(v___x_1759_, 0, v___x_1777_);
v___x_1779_ = v___x_1759_;
goto v_reusejp_1778_;
}
else
{
lean_object* v_reuseFailAlloc_1815_; 
v_reuseFailAlloc_1815_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1815_, 0, v___x_1777_);
lean_ctor_set(v_reuseFailAlloc_1815_, 1, v___f_1769_);
v___x_1779_ = v_reuseFailAlloc_1815_;
goto v_reusejp_1778_;
}
v_reusejp_1778_:
{
lean_object* v___x_1780_; lean_object* v___x_1781_; lean_object* v___x_1782_; lean_object* v___x_1783_; lean_object* v___x_1784_; lean_object* v___x_1785_; uint8_t v___x_1786_; 
v___x_1780_ = l_StateRefT_x27_instMonad___redArg(v___x_1779_);
v___x_1781_ = l_ReaderT_instMonad___redArg(v___x_1780_);
v___x_1782_ = l_StateRefT_x27_instMonad___redArg(v___x_1781_);
v___x_1783_ = l_ReaderT_instMonad___redArg(v___x_1782_);
v___x_1784_ = lean_array_get_size(v_acc_1721_);
v___x_1785_ = lean_array_get_size(v_declInfos_1718_);
v___x_1786_ = lean_nat_dec_lt(v___x_1784_, v___x_1785_);
if (v___x_1786_ == 0)
{
lean_object* v___x_1787_; 
lean_dec_ref(v___x_1783_);
lean_dec_ref(v_declInfos_1718_);
lean_inc(v___y_1729_);
lean_inc_ref(v___y_1728_);
lean_inc(v___y_1727_);
lean_inc_ref(v___y_1726_);
lean_inc(v___y_1725_);
lean_inc_ref(v___y_1724_);
lean_inc(v___y_1723_);
lean_inc_ref(v___y_1722_);
v___x_1787_ = lean_apply_10(v_k_1719_, v_acc_1721_, v___y_1722_, v___y_1723_, v___y_1724_, v___y_1725_, v___y_1726_, v___y_1727_, v___y_1728_, v___y_1729_, lean_box(0));
return v___x_1787_;
}
else
{
lean_object* v___x_1788_; uint8_t v___x_1789_; lean_object* v___x_1790_; lean_object* v___f_1791_; lean_object* v___f_1792_; lean_object* v___x_1793_; lean_object* v___x_1794_; lean_object* v___x_1795_; lean_object* v___x_1796_; lean_object* v_snd_1797_; lean_object* v_fst_1798_; lean_object* v_fst_1799_; lean_object* v_snd_1800_; lean_object* v___x_1801_; lean_object* v___f_1802_; lean_object* v___x_1803_; 
v___x_1788_ = lean_box(0);
v___x_1789_ = 0;
v___x_1790_ = l_Lean_instInhabitedExpr;
v___f_1791_ = lean_alloc_closure((void*)(l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__0___boxed), 12, 2);
lean_closure_set(v___f_1791_, 0, v___x_1783_);
lean_closure_set(v___f_1791_, 1, v___x_1790_);
v___f_1792_ = lean_alloc_closure((void*)(l_Pi_instInhabited___redArg___lam__0), 2, 1);
lean_closure_set(v___f_1792_, 0, v___f_1791_);
v___x_1793_ = lean_box(v___x_1789_);
v___x_1794_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1794_, 0, v___x_1793_);
lean_ctor_set(v___x_1794_, 1, v___f_1792_);
v___x_1795_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1795_, 0, v___x_1788_);
lean_ctor_set(v___x_1795_, 1, v___x_1794_);
v___x_1796_ = lean_array_get(v___x_1795_, v_declInfos_1718_, v___x_1784_);
lean_dec_ref_known(v___x_1795_, 2);
v_snd_1797_ = lean_ctor_get(v___x_1796_, 1);
lean_inc(v_snd_1797_);
v_fst_1798_ = lean_ctor_get(v___x_1796_, 0);
lean_inc(v_fst_1798_);
lean_dec(v___x_1796_);
v_fst_1799_ = lean_ctor_get(v_snd_1797_, 0);
lean_inc(v_fst_1799_);
v_snd_1800_ = lean_ctor_get(v_snd_1797_, 1);
lean_inc(v_snd_1800_);
lean_dec(v_snd_1797_);
v___x_1801_ = lean_box(v_kind_1720_);
lean_inc_ref(v_acc_1721_);
v___f_1802_ = lean_alloc_closure((void*)(l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__1___boxed), 14, 4);
lean_closure_set(v___f_1802_, 0, v_acc_1721_);
lean_closure_set(v___f_1802_, 1, v_declInfos_1718_);
lean_closure_set(v___f_1802_, 2, v_k_1719_);
lean_closure_set(v___f_1802_, 3, v___x_1801_);
lean_inc(v___y_1729_);
lean_inc_ref(v___y_1728_);
lean_inc(v___y_1727_);
lean_inc_ref(v___y_1726_);
lean_inc(v___y_1725_);
lean_inc_ref(v___y_1724_);
lean_inc(v___y_1723_);
lean_inc_ref(v___y_1722_);
v___x_1803_ = lean_apply_10(v_snd_1800_, v_acc_1721_, v___y_1722_, v___y_1723_, v___y_1724_, v___y_1725_, v___y_1726_, v___y_1727_, v___y_1728_, v___y_1729_, lean_box(0));
if (lean_obj_tag(v___x_1803_) == 0)
{
lean_object* v_a_1804_; uint8_t v___x_1805_; lean_object* v___x_1806_; 
v_a_1804_ = lean_ctor_get(v___x_1803_, 0);
lean_inc(v_a_1804_);
lean_dec_ref_known(v___x_1803_, 1);
v___x_1805_ = lean_unbox(v_fst_1799_);
lean_dec(v_fst_1799_);
v___x_1806_ = l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg(v_fst_1798_, v___x_1805_, v_a_1804_, v___f_1802_, v_kind_1720_, v___y_1722_, v___y_1723_, v___y_1724_, v___y_1725_, v___y_1726_, v___y_1727_, v___y_1728_, v___y_1729_);
return v___x_1806_;
}
else
{
lean_object* v_a_1807_; lean_object* v___x_1809_; uint8_t v_isShared_1810_; uint8_t v_isSharedCheck_1814_; 
lean_dec_ref(v___f_1802_);
lean_dec(v_fst_1799_);
lean_dec(v_fst_1798_);
v_a_1807_ = lean_ctor_get(v___x_1803_, 0);
v_isSharedCheck_1814_ = !lean_is_exclusive(v___x_1803_);
if (v_isSharedCheck_1814_ == 0)
{
v___x_1809_ = v___x_1803_;
v_isShared_1810_ = v_isSharedCheck_1814_;
goto v_resetjp_1808_;
}
else
{
lean_inc(v_a_1807_);
lean_dec(v___x_1803_);
v___x_1809_ = lean_box(0);
v_isShared_1810_ = v_isSharedCheck_1814_;
goto v_resetjp_1808_;
}
v_resetjp_1808_:
{
lean_object* v___x_1812_; 
if (v_isShared_1810_ == 0)
{
v___x_1812_ = v___x_1809_;
goto v_reusejp_1811_;
}
else
{
lean_object* v_reuseFailAlloc_1813_; 
v_reuseFailAlloc_1813_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1813_, 0, v_a_1807_);
v___x_1812_ = v_reuseFailAlloc_1813_;
goto v_reusejp_1811_;
}
v_reusejp_1811_:
{
return v___x_1812_;
}
}
}
}
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___lam__1(lean_object* v_acc_1827_, lean_object* v_declInfos_1828_, lean_object* v_k_1829_, uint8_t v_kind_1830_, lean_object* v_x_1831_, lean_object* v___y_1832_, lean_object* v___y_1833_, lean_object* v___y_1834_, lean_object* v___y_1835_, lean_object* v___y_1836_, lean_object* v___y_1837_, lean_object* v___y_1838_, lean_object* v___y_1839_){
_start:
{
lean_object* v___x_1841_; lean_object* v___x_1842_; 
v___x_1841_ = lean_array_push(v_acc_1827_, v_x_1831_);
v___x_1842_ = l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14(v_declInfos_1828_, v_k_1829_, v_kind_1830_, v___x_1841_, v___y_1832_, v___y_1833_, v___y_1834_, v___y_1835_, v___y_1836_, v___y_1837_, v___y_1838_, v___y_1839_);
return v___x_1842_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14___boxed(lean_object* v_declInfos_1843_, lean_object* v_k_1844_, lean_object* v_kind_1845_, lean_object* v_acc_1846_, lean_object* v___y_1847_, lean_object* v___y_1848_, lean_object* v___y_1849_, lean_object* v___y_1850_, lean_object* v___y_1851_, lean_object* v___y_1852_, lean_object* v___y_1853_, lean_object* v___y_1854_, lean_object* v___y_1855_){
_start:
{
uint8_t v_kind_boxed_1856_; lean_object* v_res_1857_; 
v_kind_boxed_1856_ = lean_unbox(v_kind_1845_);
v_res_1857_ = l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14(v_declInfos_1843_, v_k_1844_, v_kind_boxed_1856_, v_acc_1846_, v___y_1847_, v___y_1848_, v___y_1849_, v___y_1850_, v___y_1851_, v___y_1852_, v___y_1853_, v___y_1854_);
lean_dec(v___y_1854_);
lean_dec_ref(v___y_1853_);
lean_dec(v___y_1852_);
lean_dec_ref(v___y_1851_);
lean_dec(v___y_1850_);
lean_dec_ref(v___y_1849_);
lean_dec(v___y_1848_);
lean_dec_ref(v___y_1847_);
return v_res_1857_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12(lean_object* v_declInfos_1860_, lean_object* v_k_1861_, uint8_t v_kind_1862_, lean_object* v___y_1863_, lean_object* v___y_1864_, lean_object* v___y_1865_, lean_object* v___y_1866_, lean_object* v___y_1867_, lean_object* v___y_1868_, lean_object* v___y_1869_, lean_object* v___y_1870_){
_start:
{
lean_object* v___x_1872_; lean_object* v___x_1873_; 
v___x_1872_ = ((lean_object*)(l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12___closed__0));
v___x_1873_ = l___private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14(v_declInfos_1860_, v_k_1861_, v_kind_1862_, v___x_1872_, v___y_1863_, v___y_1864_, v___y_1865_, v___y_1866_, v___y_1867_, v___y_1868_, v___y_1869_, v___y_1870_);
return v___x_1873_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12___boxed(lean_object* v_declInfos_1874_, lean_object* v_k_1875_, lean_object* v_kind_1876_, lean_object* v___y_1877_, lean_object* v___y_1878_, lean_object* v___y_1879_, lean_object* v___y_1880_, lean_object* v___y_1881_, lean_object* v___y_1882_, lean_object* v___y_1883_, lean_object* v___y_1884_, lean_object* v___y_1885_){
_start:
{
uint8_t v_kind_boxed_1886_; lean_object* v_res_1887_; 
v_kind_boxed_1886_ = lean_unbox(v_kind_1876_);
v_res_1887_ = l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12(v_declInfos_1874_, v_k_1875_, v_kind_boxed_1886_, v___y_1877_, v___y_1878_, v___y_1879_, v___y_1880_, v___y_1881_, v___y_1882_, v___y_1883_, v___y_1884_);
lean_dec(v___y_1884_);
lean_dec_ref(v___y_1883_);
lean_dec(v___y_1882_);
lean_dec_ref(v___y_1881_);
lean_dec(v___y_1880_);
lean_dec_ref(v___y_1879_);
lean_dec(v___y_1878_);
lean_dec_ref(v___y_1877_);
return v_res_1887_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8(lean_object* v_declInfos_1888_, lean_object* v_k_1889_, uint8_t v_kind_1890_, lean_object* v___y_1891_, lean_object* v___y_1892_, lean_object* v___y_1893_, lean_object* v___y_1894_, lean_object* v___y_1895_, lean_object* v___y_1896_, lean_object* v___y_1897_, lean_object* v___y_1898_){
_start:
{
size_t v_sz_1900_; size_t v___x_1901_; lean_object* v___x_1902_; lean_object* v___x_1903_; 
v_sz_1900_ = lean_array_size(v_declInfos_1888_);
v___x_1901_ = ((size_t)0ULL);
v___x_1902_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__11(v_sz_1900_, v___x_1901_, v_declInfos_1888_);
v___x_1903_ = l_Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12(v___x_1902_, v_k_1889_, v_kind_1890_, v___y_1891_, v___y_1892_, v___y_1893_, v___y_1894_, v___y_1895_, v___y_1896_, v___y_1897_, v___y_1898_);
return v___x_1903_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8___boxed(lean_object* v_declInfos_1904_, lean_object* v_k_1905_, lean_object* v_kind_1906_, lean_object* v___y_1907_, lean_object* v___y_1908_, lean_object* v___y_1909_, lean_object* v___y_1910_, lean_object* v___y_1911_, lean_object* v___y_1912_, lean_object* v___y_1913_, lean_object* v___y_1914_, lean_object* v___y_1915_){
_start:
{
uint8_t v_kind_boxed_1916_; lean_object* v_res_1917_; 
v_kind_boxed_1916_ = lean_unbox(v_kind_1906_);
v_res_1917_ = l_Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8(v_declInfos_1904_, v_k_1905_, v_kind_boxed_1916_, v___y_1907_, v___y_1908_, v___y_1909_, v___y_1910_, v___y_1911_, v___y_1912_, v___y_1913_, v___y_1914_);
lean_dec(v___y_1914_);
lean_dec_ref(v___y_1913_);
lean_dec(v___y_1912_);
lean_dec_ref(v___y_1911_);
lean_dec(v___y_1910_);
lean_dec_ref(v___y_1909_);
lean_dec(v___y_1908_);
lean_dec_ref(v___y_1907_);
return v_res_1917_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___lam__0(lean_object* v_snd_1918_, lean_object* v_x_1919_, lean_object* v___y_1920_, lean_object* v___y_1921_, lean_object* v___y_1922_, lean_object* v___y_1923_, lean_object* v___y_1924_, lean_object* v___y_1925_, lean_object* v___y_1926_, lean_object* v___y_1927_){
_start:
{
lean_object* v___x_1929_; 
v___x_1929_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1929_, 0, v_snd_1918_);
return v___x_1929_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___lam__0___boxed(lean_object* v_snd_1930_, lean_object* v_x_1931_, lean_object* v___y_1932_, lean_object* v___y_1933_, lean_object* v___y_1934_, lean_object* v___y_1935_, lean_object* v___y_1936_, lean_object* v___y_1937_, lean_object* v___y_1938_, lean_object* v___y_1939_, lean_object* v___y_1940_){
_start:
{
lean_object* v_res_1941_; 
v_res_1941_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___lam__0(v_snd_1930_, v_x_1931_, v___y_1932_, v___y_1933_, v___y_1934_, v___y_1935_, v___y_1936_, v___y_1937_, v___y_1938_, v___y_1939_);
lean_dec(v___y_1939_);
lean_dec_ref(v___y_1938_);
lean_dec(v___y_1937_);
lean_dec_ref(v___y_1936_);
lean_dec(v___y_1935_);
lean_dec_ref(v___y_1934_);
lean_dec(v___y_1933_);
lean_dec_ref(v___y_1932_);
lean_dec_ref(v_x_1931_);
return v_res_1941_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7(size_t v_sz_1942_, size_t v_i_1943_, lean_object* v_bs_1944_){
_start:
{
uint8_t v___x_1945_; 
v___x_1945_ = lean_usize_dec_lt(v_i_1943_, v_sz_1942_);
if (v___x_1945_ == 0)
{
return v_bs_1944_;
}
else
{
lean_object* v_v_1946_; lean_object* v_fst_1947_; lean_object* v_snd_1948_; lean_object* v___x_1950_; uint8_t v_isShared_1951_; uint8_t v_isSharedCheck_1962_; 
v_v_1946_ = lean_array_uget(v_bs_1944_, v_i_1943_);
v_fst_1947_ = lean_ctor_get(v_v_1946_, 0);
v_snd_1948_ = lean_ctor_get(v_v_1946_, 1);
v_isSharedCheck_1962_ = !lean_is_exclusive(v_v_1946_);
if (v_isSharedCheck_1962_ == 0)
{
v___x_1950_ = v_v_1946_;
v_isShared_1951_ = v_isSharedCheck_1962_;
goto v_resetjp_1949_;
}
else
{
lean_inc(v_snd_1948_);
lean_inc(v_fst_1947_);
lean_dec(v_v_1946_);
v___x_1950_ = lean_box(0);
v_isShared_1951_ = v_isSharedCheck_1962_;
goto v_resetjp_1949_;
}
v_resetjp_1949_:
{
lean_object* v___x_1952_; lean_object* v_bs_x27_1953_; lean_object* v___f_1954_; lean_object* v___x_1956_; 
v___x_1952_ = lean_unsigned_to_nat(0u);
v_bs_x27_1953_ = lean_array_uset(v_bs_1944_, v_i_1943_, v___x_1952_);
v___f_1954_ = lean_alloc_closure((void*)(l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___lam__0___boxed), 11, 1);
lean_closure_set(v___f_1954_, 0, v_snd_1948_);
if (v_isShared_1951_ == 0)
{
lean_ctor_set(v___x_1950_, 1, v___f_1954_);
v___x_1956_ = v___x_1950_;
goto v_reusejp_1955_;
}
else
{
lean_object* v_reuseFailAlloc_1961_; 
v_reuseFailAlloc_1961_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1961_, 0, v_fst_1947_);
lean_ctor_set(v_reuseFailAlloc_1961_, 1, v___f_1954_);
v___x_1956_ = v_reuseFailAlloc_1961_;
goto v_reusejp_1955_;
}
v_reusejp_1955_:
{
size_t v___x_1957_; size_t v___x_1958_; lean_object* v___x_1959_; 
v___x_1957_ = ((size_t)1ULL);
v___x_1958_ = lean_usize_add(v_i_1943_, v___x_1957_);
v___x_1959_ = lean_array_uset(v_bs_x27_1953_, v_i_1943_, v___x_1956_);
v_i_1943_ = v___x_1958_;
v_bs_1944_ = v___x_1959_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7___boxed(lean_object* v_sz_1963_, lean_object* v_i_1964_, lean_object* v_bs_1965_){
_start:
{
size_t v_sz_boxed_1966_; size_t v_i_boxed_1967_; lean_object* v_res_1968_; 
v_sz_boxed_1966_ = lean_unbox_usize(v_sz_1963_);
lean_dec(v_sz_1963_);
v_i_boxed_1967_ = lean_unbox_usize(v_i_1964_);
lean_dec(v_i_1964_);
v_res_1968_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7(v_sz_boxed_1966_, v_i_boxed_1967_, v_bs_1965_);
return v_res_1968_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4(lean_object* v_declInfos_1969_, lean_object* v_k_1970_, uint8_t v_kind_1971_, lean_object* v___y_1972_, lean_object* v___y_1973_, lean_object* v___y_1974_, lean_object* v___y_1975_, lean_object* v___y_1976_, lean_object* v___y_1977_, lean_object* v___y_1978_, lean_object* v___y_1979_){
_start:
{
size_t v_sz_1981_; size_t v___x_1982_; lean_object* v___x_1983_; lean_object* v___x_1984_; 
v_sz_1981_ = lean_array_size(v_declInfos_1969_);
v___x_1982_ = ((size_t)0ULL);
v___x_1983_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__7(v_sz_1981_, v___x_1982_, v_declInfos_1969_);
v___x_1984_ = l_Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8(v___x_1983_, v_k_1970_, v_kind_1971_, v___y_1972_, v___y_1973_, v___y_1974_, v___y_1975_, v___y_1976_, v___y_1977_, v___y_1978_, v___y_1979_);
return v___x_1984_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4___boxed(lean_object* v_declInfos_1985_, lean_object* v_k_1986_, lean_object* v_kind_1987_, lean_object* v___y_1988_, lean_object* v___y_1989_, lean_object* v___y_1990_, lean_object* v___y_1991_, lean_object* v___y_1992_, lean_object* v___y_1993_, lean_object* v___y_1994_, lean_object* v___y_1995_, lean_object* v___y_1996_){
_start:
{
uint8_t v_kind_boxed_1997_; lean_object* v_res_1998_; 
v_kind_boxed_1997_ = lean_unbox(v_kind_1987_);
v_res_1998_ = l_Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4(v_declInfos_1985_, v_k_1986_, v_kind_boxed_1997_, v___y_1988_, v___y_1989_, v___y_1990_, v___y_1991_, v___y_1992_, v___y_1993_, v___y_1994_, v___y_1995_);
lean_dec(v___y_1995_);
lean_dec_ref(v___y_1994_);
lean_dec(v___y_1993_);
lean_dec_ref(v___y_1992_);
lean_dec(v___y_1991_);
lean_dec_ref(v___y_1990_);
lean_dec(v___y_1989_);
lean_dec_ref(v___y_1988_);
return v_res_1998_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___redArg(lean_object* v_as_1999_, size_t v_sz_2000_, size_t v_i_2001_, lean_object* v_b_2002_, lean_object* v___y_2003_, lean_object* v___y_2004_, lean_object* v___y_2005_, lean_object* v___y_2006_, lean_object* v___y_2007_, lean_object* v___y_2008_, lean_object* v___y_2009_){
_start:
{
uint8_t v___x_2011_; 
v___x_2011_ = lean_usize_dec_lt(v_i_2001_, v_sz_2000_);
if (v___x_2011_ == 0)
{
lean_object* v___x_2012_; 
v___x_2012_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2012_, 0, v_b_2002_);
return v___x_2012_;
}
else
{
lean_object* v_snd_2013_; lean_object* v_fst_2014_; lean_object* v___x_2016_; uint8_t v_isShared_2017_; uint8_t v_isSharedCheck_2062_; 
v_snd_2013_ = lean_ctor_get(v_b_2002_, 1);
v_fst_2014_ = lean_ctor_get(v_b_2002_, 0);
v_isSharedCheck_2062_ = !lean_is_exclusive(v_b_2002_);
if (v_isSharedCheck_2062_ == 0)
{
v___x_2016_ = v_b_2002_;
v_isShared_2017_ = v_isSharedCheck_2062_;
goto v_resetjp_2015_;
}
else
{
lean_inc(v_snd_2013_);
lean_inc(v_fst_2014_);
lean_dec(v_b_2002_);
v___x_2016_ = lean_box(0);
v_isShared_2017_ = v_isSharedCheck_2062_;
goto v_resetjp_2015_;
}
v_resetjp_2015_:
{
lean_object* v_array_2018_; lean_object* v_start_2019_; lean_object* v_stop_2020_; uint8_t v___x_2021_; 
v_array_2018_ = lean_ctor_get(v_snd_2013_, 0);
v_start_2019_ = lean_ctor_get(v_snd_2013_, 1);
v_stop_2020_ = lean_ctor_get(v_snd_2013_, 2);
v___x_2021_ = lean_nat_dec_lt(v_start_2019_, v_stop_2020_);
if (v___x_2021_ == 0)
{
lean_object* v___x_2023_; 
if (v_isShared_2017_ == 0)
{
v___x_2023_ = v___x_2016_;
goto v_reusejp_2022_;
}
else
{
lean_object* v_reuseFailAlloc_2025_; 
v_reuseFailAlloc_2025_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2025_, 0, v_fst_2014_);
lean_ctor_set(v_reuseFailAlloc_2025_, 1, v_snd_2013_);
v___x_2023_ = v_reuseFailAlloc_2025_;
goto v_reusejp_2022_;
}
v_reusejp_2022_:
{
lean_object* v___x_2024_; 
v___x_2024_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2024_, 0, v___x_2023_);
return v___x_2024_;
}
}
else
{
lean_object* v___x_2027_; uint8_t v_isShared_2028_; uint8_t v_isSharedCheck_2058_; 
lean_inc(v_stop_2020_);
lean_inc(v_start_2019_);
lean_inc_ref(v_array_2018_);
v_isSharedCheck_2058_ = !lean_is_exclusive(v_snd_2013_);
if (v_isSharedCheck_2058_ == 0)
{
lean_object* v_unused_2059_; lean_object* v_unused_2060_; lean_object* v_unused_2061_; 
v_unused_2059_ = lean_ctor_get(v_snd_2013_, 2);
lean_dec(v_unused_2059_);
v_unused_2060_ = lean_ctor_get(v_snd_2013_, 1);
lean_dec(v_unused_2060_);
v_unused_2061_ = lean_ctor_get(v_snd_2013_, 0);
lean_dec(v_unused_2061_);
v___x_2027_ = v_snd_2013_;
v_isShared_2028_ = v_isSharedCheck_2058_;
goto v_resetjp_2026_;
}
else
{
lean_dec(v_snd_2013_);
v___x_2027_ = lean_box(0);
v_isShared_2028_ = v_isSharedCheck_2058_;
goto v_resetjp_2026_;
}
v_resetjp_2026_:
{
lean_object* v_sortInfo_2029_; lean_object* v___x_2030_; lean_object* v_a_2031_; lean_object* v___x_2032_; lean_object* v___x_2033_; lean_object* v___x_2035_; 
v_sortInfo_2029_ = lean_ctor_get(v___y_2003_, 1);
v___x_2030_ = lean_array_fget(v_array_2018_, v_start_2019_);
v_a_2031_ = lean_array_uget_borrowed(v_as_1999_, v_i_2001_);
v___x_2032_ = lean_unsigned_to_nat(1u);
v___x_2033_ = lean_nat_add(v_start_2019_, v___x_2032_);
lean_dec(v_start_2019_);
if (v_isShared_2028_ == 0)
{
lean_ctor_set(v___x_2027_, 1, v___x_2033_);
v___x_2035_ = v___x_2027_;
goto v_reusejp_2034_;
}
else
{
lean_object* v_reuseFailAlloc_2057_; 
v_reuseFailAlloc_2057_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_2057_, 0, v_array_2018_);
lean_ctor_set(v_reuseFailAlloc_2057_, 1, v___x_2033_);
lean_ctor_set(v_reuseFailAlloc_2057_, 2, v_stop_2020_);
v___x_2035_ = v_reuseFailAlloc_2057_;
goto v_reusejp_2034_;
}
v_reusejp_2034_:
{
lean_object* v___x_2036_; lean_object* v___x_2037_; lean_object* v___x_2038_; 
v___x_2036_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_sortInfo_2029_, v___x_2030_);
lean_dec(v___x_2030_);
lean_inc(v_a_2031_);
v___x_2037_ = l_Lean_Meta_Tactic_BVDecide_EPR_BvSortInfo_mkGuard(v___x_2036_, v_a_2031_);
v___x_2038_ = l_Lean_Meta_Sym_shareCommonInc(v___x_2037_, v___y_2004_, v___y_2005_, v___y_2006_, v___y_2007_, v___y_2008_, v___y_2009_);
if (lean_obj_tag(v___x_2038_) == 0)
{
lean_object* v_a_2039_; lean_object* v___x_2040_; lean_object* v___x_2042_; 
v_a_2039_ = lean_ctor_get(v___x_2038_, 0);
lean_inc(v_a_2039_);
lean_dec_ref_known(v___x_2038_, 1);
v___x_2040_ = lean_box(0);
if (v_isShared_2017_ == 0)
{
lean_ctor_set(v___x_2016_, 1, v_a_2039_);
lean_ctor_set(v___x_2016_, 0, v___x_2040_);
v___x_2042_ = v___x_2016_;
goto v_reusejp_2041_;
}
else
{
lean_object* v_reuseFailAlloc_2048_; 
v_reuseFailAlloc_2048_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2048_, 0, v___x_2040_);
lean_ctor_set(v_reuseFailAlloc_2048_, 1, v_a_2039_);
v___x_2042_ = v_reuseFailAlloc_2048_;
goto v_reusejp_2041_;
}
v_reusejp_2041_:
{
lean_object* v___x_2043_; lean_object* v___x_2044_; size_t v___x_2045_; size_t v___x_2046_; 
v___x_2043_ = lean_array_push(v_fst_2014_, v___x_2042_);
v___x_2044_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2044_, 0, v___x_2043_);
lean_ctor_set(v___x_2044_, 1, v___x_2035_);
v___x_2045_ = ((size_t)1ULL);
v___x_2046_ = lean_usize_add(v_i_2001_, v___x_2045_);
v_i_2001_ = v___x_2046_;
v_b_2002_ = v___x_2044_;
goto _start;
}
}
else
{
lean_object* v_a_2049_; lean_object* v___x_2051_; uint8_t v_isShared_2052_; uint8_t v_isSharedCheck_2056_; 
lean_dec_ref(v___x_2035_);
lean_del_object(v___x_2016_);
lean_dec(v_fst_2014_);
v_a_2049_ = lean_ctor_get(v___x_2038_, 0);
v_isSharedCheck_2056_ = !lean_is_exclusive(v___x_2038_);
if (v_isSharedCheck_2056_ == 0)
{
v___x_2051_ = v___x_2038_;
v_isShared_2052_ = v_isSharedCheck_2056_;
goto v_resetjp_2050_;
}
else
{
lean_inc(v_a_2049_);
lean_dec(v___x_2038_);
v___x_2051_ = lean_box(0);
v_isShared_2052_ = v_isSharedCheck_2056_;
goto v_resetjp_2050_;
}
v_resetjp_2050_:
{
lean_object* v___x_2054_; 
if (v_isShared_2052_ == 0)
{
v___x_2054_ = v___x_2051_;
goto v_reusejp_2053_;
}
else
{
lean_object* v_reuseFailAlloc_2055_; 
v_reuseFailAlloc_2055_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2055_, 0, v_a_2049_);
v___x_2054_ = v_reuseFailAlloc_2055_;
goto v_reusejp_2053_;
}
v_reusejp_2053_:
{
return v___x_2054_;
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___redArg___boxed(lean_object* v_as_2063_, lean_object* v_sz_2064_, lean_object* v_i_2065_, lean_object* v_b_2066_, lean_object* v___y_2067_, lean_object* v___y_2068_, lean_object* v___y_2069_, lean_object* v___y_2070_, lean_object* v___y_2071_, lean_object* v___y_2072_, lean_object* v___y_2073_, lean_object* v___y_2074_){
_start:
{
size_t v_sz_boxed_2075_; size_t v_i_boxed_2076_; lean_object* v_res_2077_; 
v_sz_boxed_2075_ = lean_unbox_usize(v_sz_2064_);
lean_dec(v_sz_2064_);
v_i_boxed_2076_ = lean_unbox_usize(v_i_2065_);
lean_dec(v_i_2065_);
v_res_2077_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___redArg(v_as_2063_, v_sz_boxed_2075_, v_i_boxed_2076_, v_b_2066_, v___y_2067_, v___y_2068_, v___y_2069_, v___y_2070_, v___y_2071_, v___y_2072_, v___y_2073_);
lean_dec(v___y_2073_);
lean_dec_ref(v___y_2072_);
lean_dec(v___y_2071_);
lean_dec_ref(v___y_2070_);
lean_dec(v___y_2069_);
lean_dec_ref(v___y_2068_);
lean_dec_ref(v___y_2067_);
lean_dec_ref(v_as_2063_);
return v_res_2077_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__3(void){
_start:
{
lean_object* v___x_2081_; lean_object* v___x_2082_; lean_object* v___x_2083_; lean_object* v___x_2084_; lean_object* v___x_2085_; lean_object* v___x_2086_; 
v___x_2081_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__2));
v___x_2082_ = lean_unsigned_to_nat(4u);
v___x_2083_ = lean_unsigned_to_nat(175u);
v___x_2084_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__1));
v___x_2085_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__0));
v___x_2086_ = l_mkPanicMessageWithDecl(v___x_2085_, v___x_2084_, v___x_2083_, v___x_2082_, v___x_2081_);
return v___x_2086_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1(lean_object* v___x_2089_, lean_object* v_boundSorts_2090_, lean_object* v_value_2091_, lean_object* v_name_2092_, lean_object* v_source_2093_, lean_object* v_args_2094_, lean_object* v_body_2095_, lean_object* v___y_2096_, lean_object* v___y_2097_, lean_object* v___y_2098_, lean_object* v___y_2099_, lean_object* v___y_2100_, lean_object* v___y_2101_, lean_object* v___y_2102_, lean_object* v___y_2103_){
_start:
{
lean_object* v___x_2105_; 
v___x_2105_ = l_Lean_Meta_Sym_shareCommon(v_body_2095_, v___y_2098_, v___y_2099_, v___y_2100_, v___y_2101_, v___y_2102_, v___y_2103_);
if (lean_obj_tag(v___x_2105_) == 0)
{
lean_object* v_a_2106_; lean_object* v___x_2107_; uint8_t v___x_2108_; 
v_a_2106_ = lean_ctor_get(v___x_2105_, 0);
lean_inc(v_a_2106_);
lean_dec_ref_known(v___x_2105_, 1);
v___x_2107_ = lean_array_get_size(v_args_2094_);
v___x_2108_ = lean_nat_dec_eq(v___x_2107_, v___x_2089_);
if (v___x_2108_ == 0)
{
lean_object* v___x_2109_; lean_object* v___x_2110_; 
lean_dec(v_a_2106_);
lean_dec_ref(v_args_2094_);
lean_dec(v_source_2093_);
lean_dec(v_name_2092_);
lean_dec_ref(v_value_2091_);
lean_dec_ref(v_boundSorts_2090_);
lean_dec(v___x_2089_);
v___x_2109_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__3, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__3_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__3);
v___x_2110_ = l_panic___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__1(v___x_2109_, v___y_2096_, v___y_2097_, v___y_2098_, v___y_2099_, v___y_2100_, v___y_2101_, v___y_2102_, v___y_2103_);
return v___x_2110_;
}
else
{
lean_object* v___x_2111_; lean_object* v___x_2112_; lean_object* v___x_2113_; lean_object* v___x_2114_; lean_object* v___f_2115_; lean_object* v___x_2116_; size_t v_sz_2117_; size_t v___x_2118_; lean_object* v___x_2119_; 
v___x_2111_ = lean_unsigned_to_nat(0u);
v___x_2112_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___closed__4));
lean_inc_ref(v_boundSorts_2090_);
v___x_2113_ = l_Array_toSubarray___redArg(v_boundSorts_2090_, v___x_2111_, v___x_2089_);
v___x_2114_ = lean_box(v___x_2108_);
lean_inc_ref(v___x_2113_);
lean_inc_ref(v_args_2094_);
v___f_2115_ = lean_alloc_closure((void*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___boxed), 20, 10);
lean_closure_set(v___f_2115_, 0, v___x_2111_);
lean_closure_set(v___f_2115_, 1, v_args_2094_);
lean_closure_set(v___f_2115_, 2, v___x_2107_);
lean_closure_set(v___f_2115_, 3, v___x_2113_);
lean_closure_set(v___f_2115_, 4, v_value_2091_);
lean_closure_set(v___f_2115_, 5, v_a_2106_);
lean_closure_set(v___f_2115_, 6, v___x_2114_);
lean_closure_set(v___f_2115_, 7, v_name_2092_);
lean_closure_set(v___f_2115_, 8, v_source_2093_);
lean_closure_set(v___f_2115_, 9, v_boundSorts_2090_);
v___x_2116_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2116_, 0, v___x_2112_);
lean_ctor_set(v___x_2116_, 1, v___x_2113_);
v_sz_2117_ = lean_array_size(v_args_2094_);
v___x_2118_ = ((size_t)0ULL);
v___x_2119_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___redArg(v_args_2094_, v_sz_2117_, v___x_2118_, v___x_2116_, v___y_2096_, v___y_2098_, v___y_2099_, v___y_2100_, v___y_2101_, v___y_2102_, v___y_2103_);
lean_dec_ref(v_args_2094_);
if (lean_obj_tag(v___x_2119_) == 0)
{
lean_object* v_a_2120_; lean_object* v_fst_2121_; uint8_t v___x_2122_; lean_object* v___x_2123_; 
v_a_2120_ = lean_ctor_get(v___x_2119_, 0);
lean_inc(v_a_2120_);
lean_dec_ref_known(v___x_2119_, 1);
v_fst_2121_ = lean_ctor_get(v_a_2120_, 0);
lean_inc(v_fst_2121_);
lean_dec(v_a_2120_);
v___x_2122_ = 0;
v___x_2123_ = l_Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4(v_fst_2121_, v___f_2115_, v___x_2122_, v___y_2096_, v___y_2097_, v___y_2098_, v___y_2099_, v___y_2100_, v___y_2101_, v___y_2102_, v___y_2103_);
return v___x_2123_;
}
else
{
lean_object* v_a_2124_; lean_object* v___x_2126_; uint8_t v_isShared_2127_; uint8_t v_isSharedCheck_2131_; 
lean_dec_ref(v___f_2115_);
v_a_2124_ = lean_ctor_get(v___x_2119_, 0);
v_isSharedCheck_2131_ = !lean_is_exclusive(v___x_2119_);
if (v_isSharedCheck_2131_ == 0)
{
v___x_2126_ = v___x_2119_;
v_isShared_2127_ = v_isSharedCheck_2131_;
goto v_resetjp_2125_;
}
else
{
lean_inc(v_a_2124_);
lean_dec(v___x_2119_);
v___x_2126_ = lean_box(0);
v_isShared_2127_ = v_isSharedCheck_2131_;
goto v_resetjp_2125_;
}
v_resetjp_2125_:
{
lean_object* v___x_2129_; 
if (v_isShared_2127_ == 0)
{
v___x_2129_ = v___x_2126_;
goto v_reusejp_2128_;
}
else
{
lean_object* v_reuseFailAlloc_2130_; 
v_reuseFailAlloc_2130_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2130_, 0, v_a_2124_);
v___x_2129_ = v_reuseFailAlloc_2130_;
goto v_reusejp_2128_;
}
v_reusejp_2128_:
{
return v___x_2129_;
}
}
}
}
}
else
{
lean_object* v_a_2132_; lean_object* v___x_2134_; uint8_t v_isShared_2135_; uint8_t v_isSharedCheck_2139_; 
lean_dec_ref(v_args_2094_);
lean_dec(v_source_2093_);
lean_dec(v_name_2092_);
lean_dec_ref(v_value_2091_);
lean_dec_ref(v_boundSorts_2090_);
lean_dec(v___x_2089_);
v_a_2132_ = lean_ctor_get(v___x_2105_, 0);
v_isSharedCheck_2139_ = !lean_is_exclusive(v___x_2105_);
if (v_isSharedCheck_2139_ == 0)
{
v___x_2134_ = v___x_2105_;
v_isShared_2135_ = v_isSharedCheck_2139_;
goto v_resetjp_2133_;
}
else
{
lean_inc(v_a_2132_);
lean_dec(v___x_2105_);
v___x_2134_ = lean_box(0);
v_isShared_2135_ = v_isSharedCheck_2139_;
goto v_resetjp_2133_;
}
v_resetjp_2133_:
{
lean_object* v___x_2137_; 
if (v_isShared_2135_ == 0)
{
v___x_2137_ = v___x_2134_;
goto v_reusejp_2136_;
}
else
{
lean_object* v_reuseFailAlloc_2138_; 
v_reuseFailAlloc_2138_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2138_, 0, v_a_2132_);
v___x_2137_ = v_reuseFailAlloc_2138_;
goto v_reusejp_2136_;
}
v_reusejp_2136_:
{
return v___x_2137_;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___boxed(lean_object* v___x_2140_, lean_object* v_boundSorts_2141_, lean_object* v_value_2142_, lean_object* v_name_2143_, lean_object* v_source_2144_, lean_object* v_args_2145_, lean_object* v_body_2146_, lean_object* v___y_2147_, lean_object* v___y_2148_, lean_object* v___y_2149_, lean_object* v___y_2150_, lean_object* v___y_2151_, lean_object* v___y_2152_, lean_object* v___y_2153_, lean_object* v___y_2154_, lean_object* v___y_2155_){
_start:
{
lean_object* v_res_2156_; 
v_res_2156_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1(v___x_2140_, v_boundSorts_2141_, v_value_2142_, v_name_2143_, v_source_2144_, v_args_2145_, v_body_2146_, v___y_2147_, v___y_2148_, v___y_2149_, v___y_2150_, v___y_2151_, v___y_2152_, v___y_2153_, v___y_2154_);
lean_dec(v___y_2154_);
lean_dec_ref(v___y_2153_);
lean_dec(v___y_2152_);
lean_dec_ref(v___y_2151_);
lean_dec(v___y_2150_);
lean_dec_ref(v___y_2149_);
lean_dec(v___y_2148_);
lean_dec_ref(v___y_2147_);
return v_res_2156_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified(lean_object* v_hyp_2157_, lean_object* v_a_2158_, lean_object* v_a_2159_, lean_object* v_a_2160_, lean_object* v_a_2161_, lean_object* v_a_2162_, lean_object* v_a_2163_, lean_object* v_a_2164_, lean_object* v_a_2165_){
_start:
{
lean_object* v_hyp_2167_; lean_object* v_boundSorts_2168_; lean_object* v_name_2169_; lean_object* v_type_2170_; lean_object* v_value_2171_; lean_object* v_source_2172_; lean_object* v___x_2173_; lean_object* v___f_2174_; lean_object* v___x_2175_; uint8_t v___x_2176_; lean_object* v___x_2177_; 
v_hyp_2167_ = lean_ctor_get(v_hyp_2157_, 0);
lean_inc_ref(v_hyp_2167_);
v_boundSorts_2168_ = lean_ctor_get(v_hyp_2157_, 1);
lean_inc_ref(v_boundSorts_2168_);
lean_dec_ref(v_hyp_2157_);
v_name_2169_ = lean_ctor_get(v_hyp_2167_, 0);
lean_inc(v_name_2169_);
v_type_2170_ = lean_ctor_get(v_hyp_2167_, 1);
lean_inc_ref(v_type_2170_);
v_value_2171_ = lean_ctor_get(v_hyp_2167_, 2);
lean_inc_ref(v_value_2171_);
v_source_2172_ = lean_ctor_get(v_hyp_2167_, 3);
lean_inc(v_source_2172_);
lean_dec_ref(v_hyp_2167_);
v___x_2173_ = lean_array_get_size(v_boundSorts_2168_);
v___f_2174_ = lean_alloc_closure((void*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__1___boxed), 16, 5);
lean_closure_set(v___f_2174_, 0, v___x_2173_);
lean_closure_set(v___f_2174_, 1, v_boundSorts_2168_);
lean_closure_set(v___f_2174_, 2, v_value_2171_);
lean_closure_set(v___f_2174_, 3, v_name_2169_);
lean_closure_set(v___f_2174_, 4, v_source_2172_);
v___x_2175_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2175_, 0, v___x_2173_);
v___x_2176_ = 0;
v___x_2177_ = l_Lean_Meta_forallBoundedTelescope___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__5___redArg(v_type_2170_, v___x_2175_, v___f_2174_, v___x_2176_, v___x_2176_, v_a_2158_, v_a_2159_, v_a_2160_, v_a_2161_, v_a_2162_, v_a_2163_, v_a_2164_, v_a_2165_);
return v___x_2177_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___boxed(lean_object* v_hyp_2178_, lean_object* v_a_2179_, lean_object* v_a_2180_, lean_object* v_a_2181_, lean_object* v_a_2182_, lean_object* v_a_2183_, lean_object* v_a_2184_, lean_object* v_a_2185_, lean_object* v_a_2186_, lean_object* v_a_2187_){
_start:
{
lean_object* v_res_2188_; 
v_res_2188_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified(v_hyp_2178_, v_a_2179_, v_a_2180_, v_a_2181_, v_a_2182_, v_a_2183_, v_a_2184_, v_a_2185_, v_a_2186_);
lean_dec(v_a_2186_);
lean_dec_ref(v_a_2185_);
lean_dec(v_a_2184_);
lean_dec_ref(v_a_2183_);
lean_dec(v_a_2182_);
lean_dec_ref(v_a_2181_);
lean_dec(v_a_2180_);
lean_dec_ref(v_a_2179_);
return v_res_2188_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0(lean_object* v_00_u03b2_2189_, lean_object* v_m_2190_, lean_object* v_a_2191_, lean_object* v_b_2192_){
_start:
{
lean_object* v___x_2193_; 
v___x_2193_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0___redArg(v_m_2190_, v_a_2191_, v_b_2192_);
return v___x_2193_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2(lean_object* v_as_2194_, size_t v_sz_2195_, size_t v_i_2196_, lean_object* v_b_2197_, lean_object* v___y_2198_, lean_object* v___y_2199_, lean_object* v___y_2200_, lean_object* v___y_2201_, lean_object* v___y_2202_, lean_object* v___y_2203_, lean_object* v___y_2204_, lean_object* v___y_2205_){
_start:
{
lean_object* v___x_2207_; 
v___x_2207_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___redArg(v_as_2194_, v_sz_2195_, v_i_2196_, v_b_2197_, v___y_2198_);
return v___x_2207_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2___boxed(lean_object* v_as_2208_, lean_object* v_sz_2209_, lean_object* v_i_2210_, lean_object* v_b_2211_, lean_object* v___y_2212_, lean_object* v___y_2213_, lean_object* v___y_2214_, lean_object* v___y_2215_, lean_object* v___y_2216_, lean_object* v___y_2217_, lean_object* v___y_2218_, lean_object* v___y_2219_, lean_object* v___y_2220_){
_start:
{
size_t v_sz_boxed_2221_; size_t v_i_boxed_2222_; lean_object* v_res_2223_; 
v_sz_boxed_2221_ = lean_unbox_usize(v_sz_2209_);
lean_dec(v_sz_2209_);
v_i_boxed_2222_ = lean_unbox_usize(v_i_2210_);
lean_dec(v_i_2210_);
v_res_2223_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__2(v_as_2208_, v_sz_boxed_2221_, v_i_boxed_2222_, v_b_2211_, v___y_2212_, v___y_2213_, v___y_2214_, v___y_2215_, v___y_2216_, v___y_2217_, v___y_2218_, v___y_2219_);
lean_dec(v___y_2219_);
lean_dec_ref(v___y_2218_);
lean_dec(v___y_2217_);
lean_dec_ref(v___y_2216_);
lean_dec(v___y_2215_);
lean_dec_ref(v___y_2214_);
lean_dec(v___y_2213_);
lean_dec_ref(v___y_2212_);
lean_dec_ref(v_as_2208_);
return v_res_2223_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3(lean_object* v_as_2224_, size_t v_sz_2225_, size_t v_i_2226_, lean_object* v_b_2227_, lean_object* v___y_2228_, lean_object* v___y_2229_, lean_object* v___y_2230_, lean_object* v___y_2231_, lean_object* v___y_2232_, lean_object* v___y_2233_, lean_object* v___y_2234_, lean_object* v___y_2235_){
_start:
{
lean_object* v___x_2237_; 
v___x_2237_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___redArg(v_as_2224_, v_sz_2225_, v_i_2226_, v_b_2227_, v___y_2228_, v___y_2230_, v___y_2231_, v___y_2232_, v___y_2233_, v___y_2234_, v___y_2235_);
return v___x_2237_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3___boxed(lean_object* v_as_2238_, lean_object* v_sz_2239_, lean_object* v_i_2240_, lean_object* v_b_2241_, lean_object* v___y_2242_, lean_object* v___y_2243_, lean_object* v___y_2244_, lean_object* v___y_2245_, lean_object* v___y_2246_, lean_object* v___y_2247_, lean_object* v___y_2248_, lean_object* v___y_2249_, lean_object* v___y_2250_){
_start:
{
size_t v_sz_boxed_2251_; size_t v_i_boxed_2252_; lean_object* v_res_2253_; 
v_sz_boxed_2251_ = lean_unbox_usize(v_sz_2239_);
lean_dec(v_sz_2239_);
v_i_boxed_2252_ = lean_unbox_usize(v_i_2240_);
lean_dec(v_i_2240_);
v_res_2253_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__3(v_as_2238_, v_sz_boxed_2251_, v_i_boxed_2252_, v_b_2241_, v___y_2242_, v___y_2243_, v___y_2244_, v___y_2245_, v___y_2246_, v___y_2247_, v___y_2248_, v___y_2249_);
lean_dec(v___y_2249_);
lean_dec_ref(v___y_2248_);
lean_dec(v___y_2247_);
lean_dec_ref(v___y_2246_);
lean_dec(v___y_2245_);
lean_dec_ref(v___y_2244_);
lean_dec(v___y_2243_);
lean_dec_ref(v___y_2242_);
lean_dec_ref(v_as_2238_);
return v_res_2253_;
}
}
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0(lean_object* v_00_u03b2_2254_, lean_object* v_a_2255_, lean_object* v_x_2256_){
_start:
{
uint8_t v___x_2257_; 
v___x_2257_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___redArg(v_a_2255_, v_x_2256_);
return v___x_2257_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0___boxed(lean_object* v_00_u03b2_2258_, lean_object* v_a_2259_, lean_object* v_x_2260_){
_start:
{
uint8_t v_res_2261_; lean_object* v_r_2262_; 
v_res_2261_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__0(v_00_u03b2_2258_, v_a_2259_, v_x_2260_);
lean_dec(v_x_2260_);
lean_dec_ref(v_a_2259_);
v_r_2262_ = lean_box(v_res_2261_);
return v_r_2262_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1(lean_object* v_00_u03b2_2263_, lean_object* v_data_2264_){
_start:
{
lean_object* v___x_2265_; 
v___x_2265_ = l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1___redArg(v_data_2264_);
return v___x_2265_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__2(lean_object* v_00_u03b2_2266_, lean_object* v_a_2267_, lean_object* v_b_2268_, lean_object* v_x_2269_){
_start:
{
lean_object* v___x_2270_; 
v___x_2270_ = l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__2___redArg(v_a_2267_, v_b_2268_, v_x_2269_);
return v___x_2270_;
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4(lean_object* v_00_u03b2_2271_, lean_object* v_i_2272_, lean_object* v_source_2273_, lean_object* v_target_2274_){
_start:
{
lean_object* v___x_2275_; 
v___x_2275_ = l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4___redArg(v_i_2272_, v_source_2273_, v_target_2274_);
return v___x_2275_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4_spec__8(lean_object* v_00_u03b2_2276_, lean_object* v_x_2277_, lean_object* v_x_2278_){
_start:
{
lean_object* v___x_2279_; 
v___x_2279_ = l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0_spec__1_spec__4_spec__8___redArg(v_x_2277_, v_x_2278_);
return v___x_2279_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15(lean_object* v_00_u03b1_2280_, lean_object* v_name_2281_, uint8_t v_bi_2282_, lean_object* v_type_2283_, lean_object* v_k_2284_, uint8_t v_kind_2285_, lean_object* v___y_2286_, lean_object* v___y_2287_, lean_object* v___y_2288_, lean_object* v___y_2289_, lean_object* v___y_2290_, lean_object* v___y_2291_, lean_object* v___y_2292_, lean_object* v___y_2293_){
_start:
{
lean_object* v___x_2295_; 
v___x_2295_ = l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___redArg(v_name_2281_, v_bi_2282_, v_type_2283_, v_k_2284_, v_kind_2285_, v___y_2286_, v___y_2287_, v___y_2288_, v___y_2289_, v___y_2290_, v___y_2291_, v___y_2292_, v___y_2293_);
return v___x_2295_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15___boxed(lean_object* v_00_u03b1_2296_, lean_object* v_name_2297_, lean_object* v_bi_2298_, lean_object* v_type_2299_, lean_object* v_k_2300_, lean_object* v_kind_2301_, lean_object* v___y_2302_, lean_object* v___y_2303_, lean_object* v___y_2304_, lean_object* v___y_2305_, lean_object* v___y_2306_, lean_object* v___y_2307_, lean_object* v___y_2308_, lean_object* v___y_2309_, lean_object* v___y_2310_){
_start:
{
uint8_t v_bi_boxed_2311_; uint8_t v_kind_boxed_2312_; lean_object* v_res_2313_; 
v_bi_boxed_2311_ = lean_unbox(v_bi_2298_);
v_kind_boxed_2312_ = lean_unbox(v_kind_2301_);
v_res_2313_ = l_Lean_Meta_withLocalDecl___at___00__private_Lean_Meta_Basic_0__Lean_Meta_withLocalDecls_loop___at___00Lean_Meta_withLocalDecls___at___00Lean_Meta_withLocalDeclsD___at___00Lean_Meta_withLocalDeclsDND___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__4_spec__8_spec__12_spec__14_spec__15(v_00_u03b1_2296_, v_name_2297_, v_bi_boxed_2311_, v_type_2299_, v_k_2300_, v_kind_boxed_2312_, v___y_2302_, v___y_2303_, v___y_2304_, v___y_2305_, v___y_2306_, v___y_2307_, v___y_2308_, v___y_2309_);
lean_dec(v___y_2309_);
lean_dec_ref(v___y_2308_);
lean_dec(v___y_2307_);
lean_dec_ref(v___y_2306_);
lean_dec(v___y_2305_);
lean_dec_ref(v___y_2304_);
lean_dec(v___y_2303_);
lean_dec_ref(v___y_2302_);
return v_res_2313_;
}
}
LEAN_EXPORT lean_object* l_Lean_addMessageContextFull___at___00Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2_spec__2(lean_object* v_msgData_2314_, lean_object* v___y_2315_, lean_object* v___y_2316_, lean_object* v___y_2317_, lean_object* v___y_2318_){
_start:
{
lean_object* v___x_2320_; lean_object* v_env_2321_; uint8_t v___x_2322_; lean_object* v_env_2323_; lean_object* v___x_2324_; lean_object* v_toCold_2325_; lean_object* v_mctx_2326_; lean_object* v_lctx_2327_; lean_object* v_options_2328_; lean_object* v___x_2329_; lean_object* v___x_2330_; lean_object* v___x_2331_; 
v___x_2320_ = lean_st_ref_get(v___y_2318_);
v_env_2321_ = lean_ctor_get(v___x_2320_, 0);
lean_inc_ref(v_env_2321_);
lean_dec(v___x_2320_);
v___x_2322_ = 0;
v_env_2323_ = l_Lean_Environment_setRecordingDeps(v_env_2321_, v___x_2322_);
v___x_2324_ = lean_st_ref_get(v___y_2316_);
v_toCold_2325_ = lean_ctor_get(v___y_2317_, 0);
v_mctx_2326_ = lean_ctor_get(v___x_2324_, 0);
lean_inc_ref(v_mctx_2326_);
lean_dec(v___x_2324_);
v_lctx_2327_ = lean_ctor_get(v___y_2315_, 2);
v_options_2328_ = lean_ctor_get(v_toCold_2325_, 2);
lean_inc_ref(v_options_2328_);
lean_inc_ref(v_lctx_2327_);
v___x_2329_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_2329_, 0, v_env_2323_);
lean_ctor_set(v___x_2329_, 1, v_mctx_2326_);
lean_ctor_set(v___x_2329_, 2, v_lctx_2327_);
lean_ctor_set(v___x_2329_, 3, v_options_2328_);
v___x_2330_ = lean_alloc_ctor(3, 2, 0);
lean_ctor_set(v___x_2330_, 0, v___x_2329_);
lean_ctor_set(v___x_2330_, 1, v_msgData_2314_);
v___x_2331_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2331_, 0, v___x_2330_);
return v___x_2331_;
}
}
LEAN_EXPORT lean_object* l_Lean_addMessageContextFull___at___00Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2_spec__2___boxed(lean_object* v_msgData_2332_, lean_object* v___y_2333_, lean_object* v___y_2334_, lean_object* v___y_2335_, lean_object* v___y_2336_, lean_object* v___y_2337_){
_start:
{
lean_object* v_res_2338_; 
v_res_2338_ = l_Lean_addMessageContextFull___at___00Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2_spec__2(v_msgData_2332_, v___y_2333_, v___y_2334_, v___y_2335_, v___y_2336_);
lean_dec(v___y_2336_);
lean_dec_ref(v___y_2335_);
lean_dec(v___y_2334_);
lean_dec_ref(v___y_2333_);
return v_res_2338_;
}
}
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg(lean_object* v_msg_2339_, lean_object* v___y_2340_, lean_object* v___y_2341_, lean_object* v___y_2342_, lean_object* v___y_2343_){
_start:
{
lean_object* v_ref_2345_; lean_object* v___x_2346_; lean_object* v_a_2347_; lean_object* v___x_2349_; uint8_t v_isShared_2350_; uint8_t v_isSharedCheck_2355_; 
v_ref_2345_ = lean_ctor_get(v___y_2342_, 2);
v___x_2346_ = l_Lean_addMessageContextFull___at___00Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2_spec__2(v_msg_2339_, v___y_2340_, v___y_2341_, v___y_2342_, v___y_2343_);
v_a_2347_ = lean_ctor_get(v___x_2346_, 0);
v_isSharedCheck_2355_ = !lean_is_exclusive(v___x_2346_);
if (v_isSharedCheck_2355_ == 0)
{
v___x_2349_ = v___x_2346_;
v_isShared_2350_ = v_isSharedCheck_2355_;
goto v_resetjp_2348_;
}
else
{
lean_inc(v_a_2347_);
lean_dec(v___x_2346_);
v___x_2349_ = lean_box(0);
v_isShared_2350_ = v_isSharedCheck_2355_;
goto v_resetjp_2348_;
}
v_resetjp_2348_:
{
lean_object* v___x_2351_; lean_object* v___x_2353_; 
lean_inc(v_ref_2345_);
v___x_2351_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2351_, 0, v_ref_2345_);
lean_ctor_set(v___x_2351_, 1, v_a_2347_);
if (v_isShared_2350_ == 0)
{
lean_ctor_set_tag(v___x_2349_, 1);
lean_ctor_set(v___x_2349_, 0, v___x_2351_);
v___x_2353_ = v___x_2349_;
goto v_reusejp_2352_;
}
else
{
lean_object* v_reuseFailAlloc_2354_; 
v_reuseFailAlloc_2354_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2354_, 0, v___x_2351_);
v___x_2353_ = v_reuseFailAlloc_2354_;
goto v_reusejp_2352_;
}
v_reusejp_2352_:
{
return v___x_2353_;
}
}
}
}
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg___boxed(lean_object* v_msg_2356_, lean_object* v___y_2357_, lean_object* v___y_2358_, lean_object* v___y_2359_, lean_object* v___y_2360_, lean_object* v___y_2361_){
_start:
{
lean_object* v_res_2362_; 
v_res_2362_ = l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg(v_msg_2356_, v___y_2357_, v___y_2358_, v___y_2359_, v___y_2360_);
lean_dec(v___y_2360_);
lean_dec_ref(v___y_2359_);
lean_dec(v___y_2358_);
lean_dec_ref(v___y_2357_);
return v_res_2362_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__0(lean_object* v_sortInfos_2363_, size_t v_sz_2364_, size_t v_i_2365_, lean_object* v_bs_2366_){
_start:
{
uint8_t v___x_2367_; 
v___x_2367_ = lean_usize_dec_lt(v_i_2365_, v_sz_2364_);
if (v___x_2367_ == 0)
{
return v_bs_2366_;
}
else
{
lean_object* v_v_2368_; lean_object* v___x_2369_; lean_object* v_toSortInfo_2370_; lean_object* v_level_2371_; lean_object* v___x_2372_; lean_object* v_bs_x27_2373_; size_t v___x_2374_; size_t v___x_2375_; lean_object* v___x_2376_; 
v_v_2368_ = lean_array_uget_borrowed(v_bs_2366_, v_i_2365_);
v___x_2369_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_sortInfos_2363_, v_v_2368_);
v_toSortInfo_2370_ = lean_ctor_get(v___x_2369_, 0);
lean_inc_ref(v_toSortInfo_2370_);
lean_dec_ref(v___x_2369_);
v_level_2371_ = lean_ctor_get(v_toSortInfo_2370_, 1);
lean_inc(v_level_2371_);
lean_dec_ref(v_toSortInfo_2370_);
v___x_2372_ = lean_unsigned_to_nat(0u);
v_bs_x27_2373_ = lean_array_uset(v_bs_2366_, v_i_2365_, v___x_2372_);
v___x_2374_ = ((size_t)1ULL);
v___x_2375_ = lean_usize_add(v_i_2365_, v___x_2374_);
v___x_2376_ = lean_array_uset(v_bs_x27_2373_, v_i_2365_, v_level_2371_);
v_i_2365_ = v___x_2375_;
v_bs_2366_ = v___x_2376_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__0___boxed(lean_object* v_sortInfos_2378_, lean_object* v_sz_2379_, lean_object* v_i_2380_, lean_object* v_bs_2381_){
_start:
{
size_t v_sz_boxed_2382_; size_t v_i_boxed_2383_; lean_object* v_res_2384_; 
v_sz_boxed_2382_ = lean_unbox_usize(v_sz_2379_);
lean_dec(v_sz_2379_);
v_i_boxed_2383_ = lean_unbox_usize(v_i_2380_);
lean_dec(v_i_2380_);
v_res_2384_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__0(v_sortInfos_2378_, v_sz_boxed_2382_, v_i_boxed_2383_, v_bs_2381_);
lean_dec_ref(v_sortInfos_2378_);
return v_res_2384_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___redArg(lean_object* v_sortInfos_2385_, lean_object* v_as_2386_, size_t v_sz_2387_, size_t v_i_2388_, lean_object* v_b_2389_){
_start:
{
uint8_t v___x_2391_; 
v___x_2391_ = lean_usize_dec_lt(v_i_2388_, v_sz_2387_);
if (v___x_2391_ == 0)
{
lean_object* v___x_2392_; 
v___x_2392_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2392_, 0, v_b_2389_);
return v___x_2392_;
}
else
{
lean_object* v_fst_2393_; lean_object* v_snd_2394_; lean_object* v___x_2396_; uint8_t v_isShared_2397_; uint8_t v_isSharedCheck_2418_; 
v_fst_2393_ = lean_ctor_get(v_b_2389_, 0);
v_snd_2394_ = lean_ctor_get(v_b_2389_, 1);
v_isSharedCheck_2418_ = !lean_is_exclusive(v_b_2389_);
if (v_isSharedCheck_2418_ == 0)
{
v___x_2396_ = v_b_2389_;
v_isShared_2397_ = v_isSharedCheck_2418_;
goto v_resetjp_2395_;
}
else
{
lean_inc(v_snd_2394_);
lean_inc(v_fst_2393_);
lean_dec(v_b_2389_);
v___x_2396_ = lean_box(0);
v_isShared_2397_ = v_isSharedCheck_2418_;
goto v_resetjp_2395_;
}
v_resetjp_2395_:
{
lean_object* v_a_2398_; lean_object* v___x_2399_; lean_object* v_toSortInfo_2400_; lean_object* v_width_2401_; lean_object* v_elemList_2402_; lean_object* v_elemListLt_2403_; lean_object* v_type_2404_; lean_object* v_elements_2405_; lean_object* v___x_2406_; lean_object* v___x_2407_; lean_object* v___x_2408_; lean_object* v___x_2409_; lean_object* v___x_2410_; lean_object* v___x_2411_; lean_object* v___x_2413_; 
v_a_2398_ = lean_array_uget_borrowed(v_as_2386_, v_i_2388_);
v___x_2399_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x21___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateCtx_getMemProof_x3f_spec__0(v_sortInfos_2385_, v_a_2398_);
v_toSortInfo_2400_ = lean_ctor_get(v___x_2399_, 0);
lean_inc_ref(v_toSortInfo_2400_);
v_width_2401_ = lean_ctor_get(v___x_2399_, 1);
lean_inc(v_width_2401_);
v_elemList_2402_ = lean_ctor_get(v___x_2399_, 4);
lean_inc_ref_n(v_elemList_2402_, 2);
v_elemListLt_2403_ = lean_ctor_get(v___x_2399_, 5);
lean_inc_ref(v_elemListLt_2403_);
lean_dec_ref(v___x_2399_);
v_type_2404_ = lean_ctor_get(v_toSortInfo_2400_, 0);
lean_inc_ref_n(v_type_2404_, 2);
v_elements_2405_ = lean_ctor_get(v_toSortInfo_2400_, 2);
lean_inc_ref(v_elements_2405_);
lean_dec_ref(v_toSortInfo_2400_);
v___x_2406_ = l_Lean_mkNatLit(v_width_2401_);
v___x_2407_ = l_Lean_instInhabitedExpr;
v___x_2408_ = lean_unsigned_to_nat(0u);
v___x_2409_ = lean_array_get(v___x_2407_, v_elements_2405_, v___x_2408_);
lean_dec_ref(v_elements_2405_);
lean_inc(v___x_2409_);
lean_inc_ref(v___x_2406_);
v___x_2410_ = l_Lean_mkApp4(v_fst_2393_, v_type_2404_, v___x_2406_, v_elemList_2402_, v___x_2409_);
v___x_2411_ = l_Lean_mkApp5(v_snd_2394_, v_type_2404_, v___x_2406_, v_elemList_2402_, v_elemListLt_2403_, v___x_2409_);
if (v_isShared_2397_ == 0)
{
lean_ctor_set(v___x_2396_, 1, v___x_2411_);
lean_ctor_set(v___x_2396_, 0, v___x_2410_);
v___x_2413_ = v___x_2396_;
goto v_reusejp_2412_;
}
else
{
lean_object* v_reuseFailAlloc_2417_; 
v_reuseFailAlloc_2417_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2417_, 0, v___x_2410_);
lean_ctor_set(v_reuseFailAlloc_2417_, 1, v___x_2411_);
v___x_2413_ = v_reuseFailAlloc_2417_;
goto v_reusejp_2412_;
}
v_reusejp_2412_:
{
size_t v___x_2414_; size_t v___x_2415_; 
v___x_2414_ = ((size_t)1ULL);
v___x_2415_ = lean_usize_add(v_i_2388_, v___x_2414_);
v_i_2388_ = v___x_2415_;
v_b_2389_ = v___x_2413_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___redArg___boxed(lean_object* v_sortInfos_2419_, lean_object* v_as_2420_, lean_object* v_sz_2421_, lean_object* v_i_2422_, lean_object* v_b_2423_, lean_object* v___y_2424_){
_start:
{
size_t v_sz_boxed_2425_; size_t v_i_boxed_2426_; lean_object* v_res_2427_; 
v_sz_boxed_2425_ = lean_unbox_usize(v_sz_2421_);
lean_dec(v_sz_2421_);
v_i_boxed_2426_ = lean_unbox_usize(v_i_2422_);
lean_dec(v_i_2422_);
v_res_2427_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___redArg(v_sortInfos_2419_, v_as_2420_, v_sz_boxed_2425_, v_i_boxed_2426_, v_b_2423_);
lean_dec_ref(v_as_2420_);
lean_dec_ref(v_sortInfos_2419_);
return v_res_2427_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__2(void){
_start:
{
lean_object* v___x_2431_; lean_object* v___x_2432_; 
v___x_2431_ = ((lean_object*)(l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__1));
v___x_2432_ = l_Lean_stringToMessageData(v___x_2431_);
return v___x_2432_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__4(void){
_start:
{
lean_object* v___x_2434_; lean_object* v___x_2435_; 
v___x_2434_ = ((lean_object*)(l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__3));
v___x_2435_ = l_Lean_stringToMessageData(v___x_2434_);
return v___x_2435_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__5(void){
_start:
{
lean_object* v___x_2436_; lean_object* v___x_2437_; 
v___x_2436_ = l_Std_Tactic_BVDecide_EPR_BitVec_maxToBvPredArity;
v___x_2437_ = l_Nat_reprFast(v___x_2436_);
return v___x_2437_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__6(void){
_start:
{
lean_object* v___x_2438_; lean_object* v___x_2439_; 
v___x_2438_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__5, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__5_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__5);
v___x_2439_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2439_, 0, v___x_2438_);
return v___x_2439_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__7(void){
_start:
{
lean_object* v___x_2440_; lean_object* v___x_2441_; 
v___x_2440_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__6, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__6_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__6);
v___x_2441_ = l_Lean_MessageData_ofFormat(v___x_2440_);
return v___x_2441_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__8(void){
_start:
{
lean_object* v___x_2442_; lean_object* v___x_2443_; lean_object* v___x_2444_; 
v___x_2442_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__7, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__7_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__7);
v___x_2443_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__4, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__4_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__4);
v___x_2444_ = lean_alloc_ctor(7, 2, 0);
lean_ctor_set(v___x_2444_, 0, v___x_2443_);
lean_ctor_set(v___x_2444_, 1, v___x_2442_);
return v___x_2444_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__10(void){
_start:
{
lean_object* v___x_2446_; lean_object* v___x_2447_; 
v___x_2446_ = ((lean_object*)(l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__9));
v___x_2447_ = l_Lean_stringToMessageData(v___x_2446_);
return v___x_2447_;
}
}
static lean_object* _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__11(void){
_start:
{
lean_object* v___x_2448_; lean_object* v___x_2449_; lean_object* v___x_2450_; 
v___x_2448_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__10, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__10_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__10);
v___x_2449_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__8, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__8_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__8);
v___x_2450_ = lean_alloc_ctor(7, 2, 0);
lean_ctor_set(v___x_2450_, 0, v___x_2449_);
lean_ctor_set(v___x_2450_, 1, v___x_2448_);
return v___x_2450_;
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3(lean_object* v_sortInfos_2451_, lean_object* v_a_2452_, lean_object* v_a_2453_, lean_object* v___y_2454_, lean_object* v___y_2455_, lean_object* v___y_2456_, lean_object* v___y_2457_, lean_object* v___y_2458_, lean_object* v___y_2459_){
_start:
{
lean_object* v___x_2461_; 
v___x_2461_ = ((lean_object*)(l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__0));
if (lean_obj_tag(v_a_2452_) == 0)
{
lean_object* v___x_2462_; lean_object* v___x_2463_; 
v___x_2462_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2462_, 0, v_a_2453_);
v___x_2463_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2463_, 0, v___x_2462_);
return v___x_2463_;
}
else
{
lean_object* v_value_2464_; lean_object* v_key_2465_; lean_object* v_tail_2466_; lean_object* v___x_2468_; uint8_t v_isShared_2469_; uint8_t v_isSharedCheck_2570_; 
v_value_2464_ = lean_ctor_get(v_a_2452_, 1);
v_key_2465_ = lean_ctor_get(v_a_2452_, 0);
v_tail_2466_ = lean_ctor_get(v_a_2452_, 2);
v_isSharedCheck_2570_ = !lean_is_exclusive(v_a_2452_);
if (v_isSharedCheck_2570_ == 0)
{
v___x_2468_ = v_a_2452_;
v_isShared_2469_ = v_isSharedCheck_2570_;
goto v_resetjp_2467_;
}
else
{
lean_inc(v_tail_2466_);
lean_inc(v_value_2464_);
lean_inc(v_key_2465_);
lean_dec(v_a_2452_);
v___x_2468_ = lean_box(0);
v_isShared_2469_ = v_isSharedCheck_2570_;
goto v_resetjp_2467_;
}
v_resetjp_2467_:
{
lean_object* v_argumentSorts_2470_; uint8_t v_encoding_2471_; lean_object* v___y_2473_; lean_object* v___y_2474_; lean_object* v___y_2475_; lean_object* v___y_2476_; lean_object* v___y_2477_; lean_object* v___y_2478_; lean_object* v___y_2479_; lean_object* v___y_2519_; lean_object* v___y_2520_; lean_object* v___y_2521_; lean_object* v___y_2522_; lean_object* v___y_2523_; lean_object* v___y_2524_; lean_object* v___y_2536_; lean_object* v___y_2537_; lean_object* v___y_2538_; lean_object* v___y_2539_; lean_object* v___y_2540_; lean_object* v___y_2541_; lean_object* v___x_2555_; lean_object* v___x_2556_; uint8_t v___x_2557_; 
v_argumentSorts_2470_ = lean_ctor_get(v_value_2464_, 0);
v_encoding_2471_ = lean_ctor_get_uint8(v_value_2464_, sizeof(void*)*1);
v___x_2555_ = l_Std_Tactic_BVDecide_EPR_BitVec_maxToBvPredArity;
v___x_2556_ = lean_array_get_size(v_argumentSorts_2470_);
v___x_2557_ = lean_nat_dec_lt(v___x_2555_, v___x_2556_);
if (v___x_2557_ == 0)
{
v___y_2536_ = v___y_2454_;
v___y_2537_ = v___y_2455_;
v___y_2538_ = v___y_2456_;
v___y_2539_ = v___y_2457_;
v___y_2540_ = v___y_2458_;
v___y_2541_ = v___y_2459_;
goto v___jp_2535_;
}
else
{
lean_object* v___x_2558_; lean_object* v___x_2559_; lean_object* v___x_2560_; lean_object* v___x_2561_; lean_object* v_a_2562_; lean_object* v___x_2564_; uint8_t v_isShared_2565_; uint8_t v_isSharedCheck_2569_; 
lean_del_object(v___x_2468_);
lean_dec(v_tail_2466_);
lean_dec(v_value_2464_);
lean_dec_ref(v_a_2453_);
v___x_2558_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__11, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__11_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__11);
v___x_2559_ = l_Lean_MessageData_ofExpr(v_key_2465_);
v___x_2560_ = lean_alloc_ctor(7, 2, 0);
lean_ctor_set(v___x_2560_, 0, v___x_2558_);
lean_ctor_set(v___x_2560_, 1, v___x_2559_);
v___x_2561_ = l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg(v___x_2560_, v___y_2456_, v___y_2457_, v___y_2458_, v___y_2459_);
v_a_2562_ = lean_ctor_get(v___x_2561_, 0);
v_isSharedCheck_2569_ = !lean_is_exclusive(v___x_2561_);
if (v_isSharedCheck_2569_ == 0)
{
v___x_2564_ = v___x_2561_;
v_isShared_2565_ = v_isSharedCheck_2569_;
goto v_resetjp_2563_;
}
else
{
lean_inc(v_a_2562_);
lean_dec(v___x_2561_);
v___x_2564_ = lean_box(0);
v_isShared_2565_ = v_isSharedCheck_2569_;
goto v_resetjp_2563_;
}
v_resetjp_2563_:
{
lean_object* v___x_2567_; 
if (v_isShared_2565_ == 0)
{
v___x_2567_ = v___x_2564_;
goto v_reusejp_2566_;
}
else
{
lean_object* v_reuseFailAlloc_2568_; 
v_reuseFailAlloc_2568_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2568_, 0, v_a_2562_);
v___x_2567_ = v_reuseFailAlloc_2568_;
goto v_reusejp_2566_;
}
v_reusejp_2566_:
{
return v___x_2567_;
}
}
}
v___jp_2472_:
{
lean_object* v_fst_2480_; lean_object* v_snd_2481_; size_t v_sz_2482_; size_t v___x_2483_; lean_object* v___x_2484_; lean_object* v___x_2485_; lean_object* v___x_2486_; lean_object* v___x_2487_; lean_object* v___x_2488_; lean_object* v___x_2489_; 
v_fst_2480_ = lean_ctor_get(v___y_2479_, 0);
v_snd_2481_ = lean_ctor_get(v___y_2479_, 1);
v_sz_2482_ = lean_array_size(v_argumentSorts_2470_);
v___x_2483_ = ((size_t)0ULL);
lean_inc_ref(v_argumentSorts_2470_);
v___x_2484_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__0(v_sortInfos_2451_, v_sz_2482_, v___x_2483_, v_argumentSorts_2470_);
v___x_2485_ = lean_array_to_list(v___x_2484_);
lean_inc(v___x_2485_);
lean_inc(v_fst_2480_);
v___x_2486_ = l_Lean_mkConst(v_fst_2480_, v___x_2485_);
lean_inc(v_snd_2481_);
v___x_2487_ = l_Lean_mkConst(v_snd_2481_, v___x_2485_);
v___x_2488_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2488_, 0, v___x_2486_);
lean_ctor_set(v___x_2488_, 1, v___x_2487_);
v___x_2489_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___redArg(v_sortInfos_2451_, v_argumentSorts_2470_, v_sz_2482_, v___x_2483_, v___x_2488_);
if (lean_obj_tag(v___x_2489_) == 0)
{
lean_object* v_a_2490_; lean_object* v_fst_2491_; lean_object* v_snd_2492_; lean_object* v___x_2493_; lean_object* v___x_2494_; 
v_a_2490_ = lean_ctor_get(v___x_2489_, 0);
lean_inc(v_a_2490_);
lean_dec_ref_known(v___x_2489_, 1);
v_fst_2491_ = lean_ctor_get(v_a_2490_, 0);
lean_inc(v_fst_2491_);
v_snd_2492_ = lean_ctor_get(v_a_2490_, 1);
lean_inc(v_snd_2492_);
lean_dec(v_a_2490_);
lean_inc(v_key_2465_);
v___x_2493_ = l_Lean_Expr_app___override(v_fst_2491_, v_key_2465_);
v___x_2494_ = l_Lean_Meta_Sym_shareCommonInc(v___x_2493_, v___y_2476_, v___y_2474_, v___y_2475_, v___y_2473_, v___y_2477_, v___y_2478_);
if (lean_obj_tag(v___x_2494_) == 0)
{
lean_object* v_a_2495_; lean_object* v___x_2496_; lean_object* v___x_2498_; 
v_a_2495_ = lean_ctor_get(v___x_2494_, 0);
lean_inc(v_a_2495_);
lean_dec_ref_known(v___x_2494_, 1);
lean_inc(v_key_2465_);
v___x_2496_ = l_Lean_Expr_app___override(v_snd_2492_, v_key_2465_);
if (v_isShared_2469_ == 0)
{
lean_ctor_set_tag(v___x_2468_, 0);
lean_ctor_set(v___x_2468_, 2, v___x_2496_);
lean_ctor_set(v___x_2468_, 1, v_a_2495_);
lean_ctor_set(v___x_2468_, 0, v_value_2464_);
v___x_2498_ = v___x_2468_;
goto v_reusejp_2497_;
}
else
{
lean_object* v_reuseFailAlloc_2501_; 
v_reuseFailAlloc_2501_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_2501_, 0, v_value_2464_);
lean_ctor_set(v_reuseFailAlloc_2501_, 1, v_a_2495_);
lean_ctor_set(v_reuseFailAlloc_2501_, 2, v___x_2496_);
v___x_2498_ = v_reuseFailAlloc_2501_;
goto v_reusejp_2497_;
}
v_reusejp_2497_:
{
lean_object* v___x_2499_; 
v___x_2499_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0___redArg(v_a_2453_, v_key_2465_, v___x_2498_);
v_a_2452_ = v_tail_2466_;
v_a_2453_ = v___x_2499_;
goto _start;
}
}
else
{
lean_object* v_a_2502_; lean_object* v___x_2504_; uint8_t v_isShared_2505_; uint8_t v_isSharedCheck_2509_; 
lean_dec(v_snd_2492_);
lean_del_object(v___x_2468_);
lean_dec(v_tail_2466_);
lean_dec(v_key_2465_);
lean_dec(v_value_2464_);
lean_dec_ref(v_a_2453_);
v_a_2502_ = lean_ctor_get(v___x_2494_, 0);
v_isSharedCheck_2509_ = !lean_is_exclusive(v___x_2494_);
if (v_isSharedCheck_2509_ == 0)
{
v___x_2504_ = v___x_2494_;
v_isShared_2505_ = v_isSharedCheck_2509_;
goto v_resetjp_2503_;
}
else
{
lean_inc(v_a_2502_);
lean_dec(v___x_2494_);
v___x_2504_ = lean_box(0);
v_isShared_2505_ = v_isSharedCheck_2509_;
goto v_resetjp_2503_;
}
v_resetjp_2503_:
{
lean_object* v___x_2507_; 
if (v_isShared_2505_ == 0)
{
v___x_2507_ = v___x_2504_;
goto v_reusejp_2506_;
}
else
{
lean_object* v_reuseFailAlloc_2508_; 
v_reuseFailAlloc_2508_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2508_, 0, v_a_2502_);
v___x_2507_ = v_reuseFailAlloc_2508_;
goto v_reusejp_2506_;
}
v_reusejp_2506_:
{
return v___x_2507_;
}
}
}
}
else
{
lean_object* v_a_2510_; lean_object* v___x_2512_; uint8_t v_isShared_2513_; uint8_t v_isSharedCheck_2517_; 
lean_del_object(v___x_2468_);
lean_dec(v_tail_2466_);
lean_dec(v_key_2465_);
lean_dec(v_value_2464_);
lean_dec_ref(v_a_2453_);
v_a_2510_ = lean_ctor_get(v___x_2489_, 0);
v_isSharedCheck_2517_ = !lean_is_exclusive(v___x_2489_);
if (v_isSharedCheck_2517_ == 0)
{
v___x_2512_ = v___x_2489_;
v_isShared_2513_ = v_isSharedCheck_2517_;
goto v_resetjp_2511_;
}
else
{
lean_inc(v_a_2510_);
lean_dec(v___x_2489_);
v___x_2512_ = lean_box(0);
v_isShared_2513_ = v_isSharedCheck_2517_;
goto v_resetjp_2511_;
}
v_resetjp_2511_:
{
lean_object* v___x_2515_; 
if (v_isShared_2513_ == 0)
{
v___x_2515_ = v___x_2512_;
goto v_reusejp_2514_;
}
else
{
lean_object* v_reuseFailAlloc_2516_; 
v_reuseFailAlloc_2516_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2516_, 0, v_a_2510_);
v___x_2515_ = v_reuseFailAlloc_2516_;
goto v_reusejp_2514_;
}
v_reusejp_2514_:
{
return v___x_2515_;
}
}
}
}
v___jp_2518_:
{
if (v_encoding_2471_ == 0)
{
lean_object* v___x_2525_; lean_object* v___x_2526_; lean_object* v___x_2527_; lean_object* v___x_2528_; lean_object* v___x_2529_; 
v___x_2525_ = l_Std_Tactic_BVDecide_EPR_BitVec_toBvPredPropDecls;
v___x_2526_ = lean_array_get_size(v_argumentSorts_2470_);
v___x_2527_ = lean_unsigned_to_nat(1u);
v___x_2528_ = lean_nat_sub(v___x_2526_, v___x_2527_);
v___x_2529_ = lean_array_get_borrowed(v___x_2461_, v___x_2525_, v___x_2528_);
lean_dec(v___x_2528_);
v___y_2473_ = v___y_2522_;
v___y_2474_ = v___y_2520_;
v___y_2475_ = v___y_2521_;
v___y_2476_ = v___y_2519_;
v___y_2477_ = v___y_2523_;
v___y_2478_ = v___y_2524_;
v___y_2479_ = v___x_2529_;
goto v___jp_2472_;
}
else
{
lean_object* v___x_2530_; lean_object* v___x_2531_; lean_object* v___x_2532_; lean_object* v___x_2533_; lean_object* v___x_2534_; 
v___x_2530_ = l_Std_Tactic_BVDecide_EPR_BitVec_toBvPredBoolDecls;
v___x_2531_ = lean_array_get_size(v_argumentSorts_2470_);
v___x_2532_ = lean_unsigned_to_nat(1u);
v___x_2533_ = lean_nat_sub(v___x_2531_, v___x_2532_);
v___x_2534_ = lean_array_get_borrowed(v___x_2461_, v___x_2530_, v___x_2533_);
lean_dec(v___x_2533_);
v___y_2473_ = v___y_2522_;
v___y_2474_ = v___y_2520_;
v___y_2475_ = v___y_2521_;
v___y_2476_ = v___y_2519_;
v___y_2477_ = v___y_2523_;
v___y_2478_ = v___y_2524_;
v___y_2479_ = v___x_2534_;
goto v___jp_2472_;
}
}
v___jp_2535_:
{
lean_object* v___x_2542_; lean_object* v___x_2543_; uint8_t v___x_2544_; 
v___x_2542_ = lean_array_get_size(v_argumentSorts_2470_);
v___x_2543_ = lean_unsigned_to_nat(0u);
v___x_2544_ = lean_nat_dec_eq(v___x_2542_, v___x_2543_);
if (v___x_2544_ == 0)
{
v___y_2519_ = v___y_2536_;
v___y_2520_ = v___y_2537_;
v___y_2521_ = v___y_2538_;
v___y_2522_ = v___y_2539_;
v___y_2523_ = v___y_2540_;
v___y_2524_ = v___y_2541_;
goto v___jp_2518_;
}
else
{
lean_object* v___x_2545_; lean_object* v___x_2546_; lean_object* v_a_2547_; lean_object* v___x_2549_; uint8_t v_isShared_2550_; uint8_t v_isSharedCheck_2554_; 
lean_del_object(v___x_2468_);
lean_dec(v_tail_2466_);
lean_dec(v_key_2465_);
lean_dec(v_value_2464_);
lean_dec_ref(v_a_2453_);
v___x_2545_ = lean_obj_once(&l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__2, &l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__2_once, _init_l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___closed__2);
v___x_2546_ = l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg(v___x_2545_, v___y_2538_, v___y_2539_, v___y_2540_, v___y_2541_);
v_a_2547_ = lean_ctor_get(v___x_2546_, 0);
v_isSharedCheck_2554_ = !lean_is_exclusive(v___x_2546_);
if (v_isSharedCheck_2554_ == 0)
{
v___x_2549_ = v___x_2546_;
v_isShared_2550_ = v_isSharedCheck_2554_;
goto v_resetjp_2548_;
}
else
{
lean_inc(v_a_2547_);
lean_dec(v___x_2546_);
v___x_2549_ = lean_box(0);
v_isShared_2550_ = v_isSharedCheck_2554_;
goto v_resetjp_2548_;
}
v_resetjp_2548_:
{
lean_object* v___x_2552_; 
if (v_isShared_2550_ == 0)
{
v___x_2552_ = v___x_2549_;
goto v_reusejp_2551_;
}
else
{
lean_object* v_reuseFailAlloc_2553_; 
v_reuseFailAlloc_2553_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2553_, 0, v_a_2547_);
v___x_2552_ = v_reuseFailAlloc_2553_;
goto v_reusejp_2551_;
}
v_reusejp_2551_:
{
return v___x_2552_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3___boxed(lean_object* v_sortInfos_2571_, lean_object* v_a_2572_, lean_object* v_a_2573_, lean_object* v___y_2574_, lean_object* v___y_2575_, lean_object* v___y_2576_, lean_object* v___y_2577_, lean_object* v___y_2578_, lean_object* v___y_2579_, lean_object* v___y_2580_){
_start:
{
lean_object* v_res_2581_; 
v_res_2581_ = l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3(v_sortInfos_2571_, v_a_2572_, v_a_2573_, v___y_2574_, v___y_2575_, v___y_2576_, v___y_2577_, v___y_2578_, v___y_2579_);
lean_dec(v___y_2579_);
lean_dec_ref(v___y_2578_);
lean_dec(v___y_2577_);
lean_dec_ref(v___y_2576_);
lean_dec(v___y_2575_);
lean_dec_ref(v___y_2574_);
lean_dec_ref(v_sortInfos_2571_);
return v_res_2581_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__4(lean_object* v_sortInfos_2582_, lean_object* v_as_2583_, size_t v_sz_2584_, size_t v_i_2585_, lean_object* v_b_2586_, lean_object* v___y_2587_, lean_object* v___y_2588_, lean_object* v___y_2589_, lean_object* v___y_2590_, lean_object* v___y_2591_, lean_object* v___y_2592_){
_start:
{
uint8_t v___x_2594_; 
v___x_2594_ = lean_usize_dec_lt(v_i_2585_, v_sz_2584_);
if (v___x_2594_ == 0)
{
lean_object* v___x_2595_; 
v___x_2595_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2595_, 0, v_b_2586_);
return v___x_2595_;
}
else
{
lean_object* v_a_2596_; lean_object* v___x_2597_; 
v_a_2596_ = lean_array_uget_borrowed(v_as_2583_, v_i_2585_);
lean_inc(v_a_2596_);
v___x_2597_ = l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__3(v_sortInfos_2582_, v_a_2596_, v_b_2586_, v___y_2587_, v___y_2588_, v___y_2589_, v___y_2590_, v___y_2591_, v___y_2592_);
if (lean_obj_tag(v___x_2597_) == 0)
{
lean_object* v_a_2598_; lean_object* v___x_2600_; uint8_t v_isShared_2601_; uint8_t v_isSharedCheck_2610_; 
v_a_2598_ = lean_ctor_get(v___x_2597_, 0);
v_isSharedCheck_2610_ = !lean_is_exclusive(v___x_2597_);
if (v_isSharedCheck_2610_ == 0)
{
v___x_2600_ = v___x_2597_;
v_isShared_2601_ = v_isSharedCheck_2610_;
goto v_resetjp_2599_;
}
else
{
lean_inc(v_a_2598_);
lean_dec(v___x_2597_);
v___x_2600_ = lean_box(0);
v_isShared_2601_ = v_isSharedCheck_2610_;
goto v_resetjp_2599_;
}
v_resetjp_2599_:
{
if (lean_obj_tag(v_a_2598_) == 0)
{
lean_object* v_a_2602_; lean_object* v___x_2604_; 
v_a_2602_ = lean_ctor_get(v_a_2598_, 0);
lean_inc(v_a_2602_);
lean_dec_ref_known(v_a_2598_, 1);
if (v_isShared_2601_ == 0)
{
lean_ctor_set(v___x_2600_, 0, v_a_2602_);
v___x_2604_ = v___x_2600_;
goto v_reusejp_2603_;
}
else
{
lean_object* v_reuseFailAlloc_2605_; 
v_reuseFailAlloc_2605_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2605_, 0, v_a_2602_);
v___x_2604_ = v_reuseFailAlloc_2605_;
goto v_reusejp_2603_;
}
v_reusejp_2603_:
{
return v___x_2604_;
}
}
else
{
lean_object* v_a_2606_; size_t v___x_2607_; size_t v___x_2608_; 
lean_del_object(v___x_2600_);
v_a_2606_ = lean_ctor_get(v_a_2598_, 0);
lean_inc(v_a_2606_);
lean_dec_ref_known(v_a_2598_, 1);
v___x_2607_ = ((size_t)1ULL);
v___x_2608_ = lean_usize_add(v_i_2585_, v___x_2607_);
v_i_2585_ = v___x_2608_;
v_b_2586_ = v_a_2606_;
goto _start;
}
}
}
else
{
lean_object* v_a_2611_; lean_object* v___x_2613_; uint8_t v_isShared_2614_; uint8_t v_isSharedCheck_2618_; 
v_a_2611_ = lean_ctor_get(v___x_2597_, 0);
v_isSharedCheck_2618_ = !lean_is_exclusive(v___x_2597_);
if (v_isSharedCheck_2618_ == 0)
{
v___x_2613_ = v___x_2597_;
v_isShared_2614_ = v_isSharedCheck_2618_;
goto v_resetjp_2612_;
}
else
{
lean_inc(v_a_2611_);
lean_dec(v___x_2597_);
v___x_2613_ = lean_box(0);
v_isShared_2614_ = v_isSharedCheck_2618_;
goto v_resetjp_2612_;
}
v_resetjp_2612_:
{
lean_object* v___x_2616_; 
if (v_isShared_2614_ == 0)
{
v___x_2616_ = v___x_2613_;
goto v_reusejp_2615_;
}
else
{
lean_object* v_reuseFailAlloc_2617_; 
v_reuseFailAlloc_2617_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2617_, 0, v_a_2611_);
v___x_2616_ = v_reuseFailAlloc_2617_;
goto v_reusejp_2615_;
}
v_reusejp_2615_:
{
return v___x_2616_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__4___boxed(lean_object* v_sortInfos_2619_, lean_object* v_as_2620_, lean_object* v_sz_2621_, lean_object* v_i_2622_, lean_object* v_b_2623_, lean_object* v___y_2624_, lean_object* v___y_2625_, lean_object* v___y_2626_, lean_object* v___y_2627_, lean_object* v___y_2628_, lean_object* v___y_2629_, lean_object* v___y_2630_){
_start:
{
size_t v_sz_boxed_2631_; size_t v_i_boxed_2632_; lean_object* v_res_2633_; 
v_sz_boxed_2631_ = lean_unbox_usize(v_sz_2621_);
lean_dec(v_sz_2621_);
v_i_boxed_2632_ = lean_unbox_usize(v_i_2622_);
lean_dec(v_i_2622_);
v_res_2633_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__4(v_sortInfos_2619_, v_as_2620_, v_sz_boxed_2631_, v_i_boxed_2632_, v_b_2623_, v___y_2624_, v___y_2625_, v___y_2626_, v___y_2627_, v___y_2628_, v___y_2629_);
lean_dec(v___y_2629_);
lean_dec_ref(v___y_2628_);
lean_dec(v___y_2627_);
lean_dec_ref(v___y_2626_);
lean_dec(v___y_2625_);
lean_dec_ref(v___y_2624_);
lean_dec_ref(v_as_2620_);
lean_dec_ref(v_sortInfos_2619_);
return v_res_2633_;
}
}
static lean_object* _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0(void){
_start:
{
lean_object* v___x_2634_; lean_object* v___x_2635_; lean_object* v_newInfos_2636_; 
v___x_2634_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified___lam__0___closed__0);
v___x_2635_ = lean_unsigned_to_nat(0u);
v_newInfos_2636_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_newInfos_2636_, 0, v___x_2635_);
lean_ctor_set(v_newInfos_2636_, 1, v___x_2634_);
return v_newInfos_2636_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds(lean_object* v_preds_2637_, lean_object* v_sortInfos_2638_, lean_object* v_a_2639_, lean_object* v_a_2640_, lean_object* v_a_2641_, lean_object* v_a_2642_, lean_object* v_a_2643_, lean_object* v_a_2644_){
_start:
{
lean_object* v_buckets_2646_; lean_object* v_newInfos_2647_; size_t v_sz_2648_; size_t v___x_2649_; lean_object* v___x_2650_; 
v_buckets_2646_ = lean_ctor_get(v_preds_2637_, 1);
v_newInfos_2647_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0);
v_sz_2648_ = lean_array_size(v_buckets_2646_);
v___x_2649_ = ((size_t)0ULL);
v___x_2650_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__4(v_sortInfos_2638_, v_buckets_2646_, v_sz_2648_, v___x_2649_, v_newInfos_2647_, v_a_2639_, v_a_2640_, v_a_2641_, v_a_2642_, v_a_2643_, v_a_2644_);
return v___x_2650_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___boxed(lean_object* v_preds_2651_, lean_object* v_sortInfos_2652_, lean_object* v_a_2653_, lean_object* v_a_2654_, lean_object* v_a_2655_, lean_object* v_a_2656_, lean_object* v_a_2657_, lean_object* v_a_2658_, lean_object* v_a_2659_){
_start:
{
lean_object* v_res_2660_; 
v_res_2660_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds(v_preds_2651_, v_sortInfos_2652_, v_a_2653_, v_a_2654_, v_a_2655_, v_a_2656_, v_a_2657_, v_a_2658_);
lean_dec(v_a_2658_);
lean_dec_ref(v_a_2657_);
lean_dec(v_a_2656_);
lean_dec_ref(v_a_2655_);
lean_dec(v_a_2654_);
lean_dec_ref(v_a_2653_);
lean_dec_ref(v_sortInfos_2652_);
lean_dec_ref(v_preds_2651_);
return v_res_2660_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1(lean_object* v_sortInfos_2661_, lean_object* v_as_2662_, size_t v_sz_2663_, size_t v_i_2664_, lean_object* v_b_2665_, lean_object* v___y_2666_, lean_object* v___y_2667_, lean_object* v___y_2668_, lean_object* v___y_2669_, lean_object* v___y_2670_, lean_object* v___y_2671_){
_start:
{
lean_object* v___x_2673_; 
v___x_2673_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___redArg(v_sortInfos_2661_, v_as_2662_, v_sz_2663_, v_i_2664_, v_b_2665_);
return v___x_2673_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1___boxed(lean_object* v_sortInfos_2674_, lean_object* v_as_2675_, lean_object* v_sz_2676_, lean_object* v_i_2677_, lean_object* v_b_2678_, lean_object* v___y_2679_, lean_object* v___y_2680_, lean_object* v___y_2681_, lean_object* v___y_2682_, lean_object* v___y_2683_, lean_object* v___y_2684_, lean_object* v___y_2685_){
_start:
{
size_t v_sz_boxed_2686_; size_t v_i_boxed_2687_; lean_object* v_res_2688_; 
v_sz_boxed_2686_ = lean_unbox_usize(v_sz_2676_);
lean_dec(v_sz_2676_);
v_i_boxed_2687_ = lean_unbox_usize(v_i_2677_);
lean_dec(v_i_2677_);
v_res_2688_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__1(v_sortInfos_2674_, v_as_2675_, v_sz_boxed_2686_, v_i_boxed_2687_, v_b_2678_, v___y_2679_, v___y_2680_, v___y_2681_, v___y_2682_, v___y_2683_, v___y_2684_);
lean_dec(v___y_2684_);
lean_dec_ref(v___y_2683_);
lean_dec(v___y_2682_);
lean_dec_ref(v___y_2681_);
lean_dec(v___y_2680_);
lean_dec_ref(v___y_2679_);
lean_dec_ref(v_as_2675_);
lean_dec_ref(v_sortInfos_2674_);
return v_res_2688_;
}
}
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2(lean_object* v_00_u03b1_2689_, lean_object* v_msg_2690_, lean_object* v___y_2691_, lean_object* v___y_2692_, lean_object* v___y_2693_, lean_object* v___y_2694_, lean_object* v___y_2695_, lean_object* v___y_2696_){
_start:
{
lean_object* v___x_2698_; 
v___x_2698_ = l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___redArg(v_msg_2690_, v___y_2693_, v___y_2694_, v___y_2695_, v___y_2696_);
return v___x_2698_;
}
}
LEAN_EXPORT lean_object* l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2___boxed(lean_object* v_00_u03b1_2699_, lean_object* v_msg_2700_, lean_object* v___y_2701_, lean_object* v___y_2702_, lean_object* v___y_2703_, lean_object* v___y_2704_, lean_object* v___y_2705_, lean_object* v___y_2706_, lean_object* v___y_2707_){
_start:
{
lean_object* v_res_2708_; 
v_res_2708_ = l_Lean_throwError___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds_spec__2(v_00_u03b1_2699_, v_msg_2700_, v___y_2701_, v___y_2702_, v___y_2703_, v___y_2704_, v___y_2705_, v___y_2706_);
lean_dec(v___y_2706_);
lean_dec_ref(v___y_2705_);
lean_dec(v___y_2704_);
lean_dec_ref(v___y_2703_);
lean_dec(v___y_2702_);
lean_dec_ref(v___y_2701_);
return v_res_2708_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__0(lean_object* v_type_2709_, lean_object* v_value_2710_){
_start:
{
lean_object* v___x_2711_; lean_object* v___x_2712_; lean_object* v___x_2713_; 
v___x_2711_ = lean_box(0);
v___x_2712_ = lean_box(6);
v___x_2713_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_2713_, 0, v___x_2711_);
lean_ctor_set(v___x_2713_, 1, v_type_2709_);
lean_ctor_set(v___x_2713_, 2, v_value_2710_);
lean_ctor_set(v___x_2713_, 3, v___x_2712_);
return v___x_2713_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1(lean_object* v___x_2715_, lean_object* v___x_2716_, lean_object* v_n_2717_){
_start:
{
lean_object* v___x_2718_; lean_object* v___x_2719_; lean_object* v___x_2720_; lean_object* v___x_2721_; lean_object* v___x_2722_; lean_object* v___x_2723_; lean_object* v___x_2724_; lean_object* v___x_2725_; 
v___x_2718_ = l_BitVec_ofNat(v___x_2715_, v_n_2717_);
v___x_2719_ = ((lean_object*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1___closed__0));
v___x_2720_ = l_Lean_Name_mkStr2(v___x_2716_, v___x_2719_);
v___x_2721_ = lean_box(0);
v___x_2722_ = l_Lean_Expr_const___override(v___x_2720_, v___x_2721_);
v___x_2723_ = l_Lean_mkNatLit(v___x_2715_);
v___x_2724_ = l_Lean_mkNatLit(v___x_2718_);
v___x_2725_ = l_Lean_mkAppB(v___x_2722_, v___x_2723_, v___x_2724_);
return v___x_2725_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1___boxed(lean_object* v___x_2726_, lean_object* v___x_2727_, lean_object* v_n_2728_){
_start:
{
lean_object* v_res_2729_; 
v_res_2729_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1(v___x_2726_, v___x_2727_, v_n_2728_);
lean_dec(v_n_2728_);
return v_res_2729_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___redArg(lean_object* v_upperBound_2730_, lean_object* v___x_2731_, lean_object* v___x_2732_, lean_object* v_a_2733_, lean_object* v___x_2734_, lean_object* v_a_2735_, lean_object* v___x_2736_, lean_object* v_a_2737_, lean_object* v_b_2738_, lean_object* v___y_2739_, lean_object* v___y_2740_, lean_object* v___y_2741_, lean_object* v___y_2742_, lean_object* v___y_2743_, lean_object* v___y_2744_){
_start:
{
uint8_t v___x_2746_; 
v___x_2746_ = lean_nat_dec_lt(v_a_2737_, v_upperBound_2730_);
if (v___x_2746_ == 0)
{
lean_object* v___x_2747_; 
lean_dec(v_a_2737_);
lean_dec_ref(v___x_2736_);
lean_dec_ref(v_a_2735_);
lean_dec_ref(v___x_2734_);
lean_dec_ref(v_a_2733_);
lean_dec(v___x_2732_);
v___x_2747_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2747_, 0, v_b_2738_);
return v___x_2747_;
}
else
{
lean_object* v___x_2748_; lean_object* v___x_2749_; lean_object* v___x_2750_; lean_object* v___x_2751_; lean_object* v___x_2752_; lean_object* v___x_2753_; lean_object* v___x_2754_; lean_object* v___x_2755_; lean_object* v___x_2756_; lean_object* v___x_2757_; lean_object* v___x_2758_; 
v___x_2748_ = l_Lean_instInhabitedExpr;
v___x_2749_ = lean_unsigned_to_nat(1u);
v___x_2750_ = lean_array_get_borrowed(v___x_2748_, v___x_2731_, v_a_2737_);
v___x_2751_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4);
v___x_2752_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15);
lean_inc(v___x_2732_);
v___x_2753_ = l_Lean_mkNatLit(v___x_2732_);
v___x_2754_ = l_Lean_Expr_app___override(v___x_2752_, v___x_2753_);
lean_inc(v___x_2750_);
lean_inc_ref(v_a_2733_);
v___x_2755_ = l_Lean_Expr_app___override(v_a_2733_, v___x_2750_);
lean_inc_ref(v___x_2734_);
v___x_2756_ = l_Lean_mkApp3(v___x_2751_, v___x_2754_, v___x_2755_, v___x_2734_);
v___x_2757_ = l_Lean_mkNot(v___x_2756_);
lean_inc_ref(v_a_2735_);
v___x_2758_ = l_Lean_mkArrow(v_a_2735_, v___x_2757_, v___y_2743_, v___y_2744_);
if (lean_obj_tag(v___x_2758_) == 0)
{
lean_object* v_a_2759_; lean_object* v___x_2760_; 
v_a_2759_ = lean_ctor_get(v___x_2758_, 0);
lean_inc(v_a_2759_);
lean_dec_ref_known(v___x_2758_, 1);
v___x_2760_ = l_Lean_Meta_Sym_shareCommonInc(v_a_2759_, v___y_2739_, v___y_2740_, v___y_2741_, v___y_2742_, v___y_2743_, v___y_2744_);
if (lean_obj_tag(v___x_2760_) == 0)
{
lean_object* v_a_2761_; lean_object* v___x_2762_; lean_object* v___x_2763_; lean_object* v___x_2764_; lean_object* v___x_2765_; lean_object* v___x_2766_; lean_object* v___x_2767_; 
v_a_2761_ = lean_ctor_get(v___x_2760_, 0);
lean_inc(v_a_2761_);
lean_dec_ref_known(v___x_2760_, 1);
lean_inc(v___x_2750_);
lean_inc_ref(v___x_2736_);
v___x_2762_ = l_Lean_Expr_app___override(v___x_2736_, v___x_2750_);
v___x_2763_ = lean_box(0);
v___x_2764_ = lean_box(6);
v___x_2765_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_2765_, 0, v___x_2763_);
lean_ctor_set(v___x_2765_, 1, v_a_2761_);
lean_ctor_set(v___x_2765_, 2, v___x_2762_);
lean_ctor_set(v___x_2765_, 3, v___x_2764_);
v___x_2766_ = lean_array_push(v_b_2738_, v___x_2765_);
v___x_2767_ = lean_nat_add(v_a_2737_, v___x_2749_);
lean_dec(v_a_2737_);
v_a_2737_ = v___x_2767_;
v_b_2738_ = v___x_2766_;
goto _start;
}
else
{
lean_object* v_a_2769_; lean_object* v___x_2771_; uint8_t v_isShared_2772_; uint8_t v_isSharedCheck_2776_; 
lean_dec_ref(v_b_2738_);
lean_dec(v_a_2737_);
lean_dec_ref(v___x_2736_);
lean_dec_ref(v_a_2735_);
lean_dec_ref(v___x_2734_);
lean_dec_ref(v_a_2733_);
lean_dec(v___x_2732_);
v_a_2769_ = lean_ctor_get(v___x_2760_, 0);
v_isSharedCheck_2776_ = !lean_is_exclusive(v___x_2760_);
if (v_isSharedCheck_2776_ == 0)
{
v___x_2771_ = v___x_2760_;
v_isShared_2772_ = v_isSharedCheck_2776_;
goto v_resetjp_2770_;
}
else
{
lean_inc(v_a_2769_);
lean_dec(v___x_2760_);
v___x_2771_ = lean_box(0);
v_isShared_2772_ = v_isSharedCheck_2776_;
goto v_resetjp_2770_;
}
v_resetjp_2770_:
{
lean_object* v___x_2774_; 
if (v_isShared_2772_ == 0)
{
v___x_2774_ = v___x_2771_;
goto v_reusejp_2773_;
}
else
{
lean_object* v_reuseFailAlloc_2775_; 
v_reuseFailAlloc_2775_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2775_, 0, v_a_2769_);
v___x_2774_ = v_reuseFailAlloc_2775_;
goto v_reusejp_2773_;
}
v_reusejp_2773_:
{
return v___x_2774_;
}
}
}
}
else
{
lean_object* v_a_2777_; lean_object* v___x_2779_; uint8_t v_isShared_2780_; uint8_t v_isSharedCheck_2784_; 
lean_dec_ref(v_b_2738_);
lean_dec(v_a_2737_);
lean_dec_ref(v___x_2736_);
lean_dec_ref(v_a_2735_);
lean_dec_ref(v___x_2734_);
lean_dec_ref(v_a_2733_);
lean_dec(v___x_2732_);
v_a_2777_ = lean_ctor_get(v___x_2758_, 0);
v_isSharedCheck_2784_ = !lean_is_exclusive(v___x_2758_);
if (v_isSharedCheck_2784_ == 0)
{
v___x_2779_ = v___x_2758_;
v_isShared_2780_ = v_isSharedCheck_2784_;
goto v_resetjp_2778_;
}
else
{
lean_inc(v_a_2777_);
lean_dec(v___x_2758_);
v___x_2779_ = lean_box(0);
v_isShared_2780_ = v_isSharedCheck_2784_;
goto v_resetjp_2778_;
}
v_resetjp_2778_:
{
lean_object* v___x_2782_; 
if (v_isShared_2780_ == 0)
{
v___x_2782_ = v___x_2779_;
goto v_reusejp_2781_;
}
else
{
lean_object* v_reuseFailAlloc_2783_; 
v_reuseFailAlloc_2783_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2783_, 0, v_a_2777_);
v___x_2782_ = v_reuseFailAlloc_2783_;
goto v_reusejp_2781_;
}
v_reusejp_2781_:
{
return v___x_2782_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___redArg___boxed(lean_object* v_upperBound_2785_, lean_object* v___x_2786_, lean_object* v___x_2787_, lean_object* v_a_2788_, lean_object* v___x_2789_, lean_object* v_a_2790_, lean_object* v___x_2791_, lean_object* v_a_2792_, lean_object* v_b_2793_, lean_object* v___y_2794_, lean_object* v___y_2795_, lean_object* v___y_2796_, lean_object* v___y_2797_, lean_object* v___y_2798_, lean_object* v___y_2799_, lean_object* v___y_2800_){
_start:
{
lean_object* v_res_2801_; 
v_res_2801_ = l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___redArg(v_upperBound_2785_, v___x_2786_, v___x_2787_, v_a_2788_, v___x_2789_, v_a_2790_, v___x_2791_, v_a_2792_, v_b_2793_, v___y_2794_, v___y_2795_, v___y_2796_, v___y_2797_, v___y_2798_, v___y_2799_);
lean_dec(v___y_2799_);
lean_dec_ref(v___y_2798_);
lean_dec(v___y_2797_);
lean_dec_ref(v___y_2796_);
lean_dec(v___y_2795_);
lean_dec_ref(v___y_2794_);
lean_dec_ref(v___x_2786_);
lean_dec(v_upperBound_2785_);
return v_res_2801_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___redArg(lean_object* v_upperBound_2802_, lean_object* v___x_2803_, lean_object* v___x_2804_, lean_object* v_a_2805_, lean_object* v___x_2806_, lean_object* v_a_2807_, lean_object* v___x_2808_, lean_object* v_a_2809_, lean_object* v_b_2810_, lean_object* v___y_2811_, lean_object* v___y_2812_, lean_object* v___y_2813_, lean_object* v___y_2814_, lean_object* v___y_2815_, lean_object* v___y_2816_){
_start:
{
uint8_t v___x_2818_; 
v___x_2818_ = lean_nat_dec_lt(v_a_2809_, v_upperBound_2802_);
if (v___x_2818_ == 0)
{
lean_object* v___x_2819_; 
lean_dec_ref(v___x_2808_);
lean_dec_ref(v_a_2807_);
lean_dec_ref(v___x_2806_);
lean_dec_ref(v_a_2805_);
lean_dec(v___x_2804_);
v___x_2819_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2819_, 0, v_b_2810_);
return v___x_2819_;
}
else
{
lean_object* v___x_2820_; lean_object* v___x_2821_; lean_object* v___x_2822_; lean_object* v___x_2823_; lean_object* v___x_2824_; lean_object* v___x_2825_; lean_object* v___x_2826_; lean_object* v___x_2827_; lean_object* v___x_2828_; lean_object* v___x_2829_; lean_object* v___x_2830_; 
v___x_2820_ = l_Lean_instInhabitedExpr;
v___x_2821_ = lean_unsigned_to_nat(1u);
v___x_2822_ = lean_array_get_borrowed(v___x_2820_, v___x_2803_, v_a_2809_);
v___x_2823_ = lean_obj_once(&l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4, &l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4_once, _init_l_Lean_Expr_withAppAux___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom_spec__1___closed__4);
v___x_2824_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__15);
lean_inc(v___x_2804_);
v___x_2825_ = l_Lean_mkNatLit(v___x_2804_);
v___x_2826_ = l_Lean_Expr_app___override(v___x_2824_, v___x_2825_);
lean_inc(v___x_2822_);
lean_inc_ref(v_a_2805_);
v___x_2827_ = l_Lean_Expr_app___override(v_a_2805_, v___x_2822_);
lean_inc_ref(v___x_2806_);
v___x_2828_ = l_Lean_mkApp3(v___x_2823_, v___x_2826_, v___x_2827_, v___x_2806_);
v___x_2829_ = l_Lean_mkNot(v___x_2828_);
lean_inc_ref(v_a_2807_);
v___x_2830_ = l_Lean_mkArrow(v_a_2807_, v___x_2829_, v___y_2815_, v___y_2816_);
if (lean_obj_tag(v___x_2830_) == 0)
{
lean_object* v_a_2831_; lean_object* v___x_2832_; 
v_a_2831_ = lean_ctor_get(v___x_2830_, 0);
lean_inc(v_a_2831_);
lean_dec_ref_known(v___x_2830_, 1);
v___x_2832_ = l_Lean_Meta_Sym_shareCommonInc(v_a_2831_, v___y_2811_, v___y_2812_, v___y_2813_, v___y_2814_, v___y_2815_, v___y_2816_);
if (lean_obj_tag(v___x_2832_) == 0)
{
lean_object* v_a_2833_; lean_object* v___x_2834_; lean_object* v___x_2835_; lean_object* v___x_2836_; lean_object* v___x_2837_; lean_object* v___x_2838_; lean_object* v___x_2839_; lean_object* v___x_2840_; 
v_a_2833_ = lean_ctor_get(v___x_2832_, 0);
lean_inc(v_a_2833_);
lean_dec_ref_known(v___x_2832_, 1);
lean_inc(v___x_2822_);
lean_inc_ref(v___x_2808_);
v___x_2834_ = l_Lean_Expr_app___override(v___x_2808_, v___x_2822_);
v___x_2835_ = lean_box(0);
v___x_2836_ = lean_box(6);
v___x_2837_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_2837_, 0, v___x_2835_);
lean_ctor_set(v___x_2837_, 1, v_a_2833_);
lean_ctor_set(v___x_2837_, 2, v___x_2834_);
lean_ctor_set(v___x_2837_, 3, v___x_2836_);
v___x_2838_ = lean_array_push(v_b_2810_, v___x_2837_);
v___x_2839_ = lean_nat_add(v_a_2809_, v___x_2821_);
v___x_2840_ = l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___redArg(v_upperBound_2802_, v___x_2803_, v___x_2804_, v_a_2805_, v___x_2806_, v_a_2807_, v___x_2808_, v___x_2839_, v___x_2838_, v___y_2811_, v___y_2812_, v___y_2813_, v___y_2814_, v___y_2815_, v___y_2816_);
return v___x_2840_;
}
else
{
lean_object* v_a_2841_; lean_object* v___x_2843_; uint8_t v_isShared_2844_; uint8_t v_isSharedCheck_2848_; 
lean_dec_ref(v_b_2810_);
lean_dec_ref(v___x_2808_);
lean_dec_ref(v_a_2807_);
lean_dec_ref(v___x_2806_);
lean_dec_ref(v_a_2805_);
lean_dec(v___x_2804_);
v_a_2841_ = lean_ctor_get(v___x_2832_, 0);
v_isSharedCheck_2848_ = !lean_is_exclusive(v___x_2832_);
if (v_isSharedCheck_2848_ == 0)
{
v___x_2843_ = v___x_2832_;
v_isShared_2844_ = v_isSharedCheck_2848_;
goto v_resetjp_2842_;
}
else
{
lean_inc(v_a_2841_);
lean_dec(v___x_2832_);
v___x_2843_ = lean_box(0);
v_isShared_2844_ = v_isSharedCheck_2848_;
goto v_resetjp_2842_;
}
v_resetjp_2842_:
{
lean_object* v___x_2846_; 
if (v_isShared_2844_ == 0)
{
v___x_2846_ = v___x_2843_;
goto v_reusejp_2845_;
}
else
{
lean_object* v_reuseFailAlloc_2847_; 
v_reuseFailAlloc_2847_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2847_, 0, v_a_2841_);
v___x_2846_ = v_reuseFailAlloc_2847_;
goto v_reusejp_2845_;
}
v_reusejp_2845_:
{
return v___x_2846_;
}
}
}
}
else
{
lean_object* v_a_2849_; lean_object* v___x_2851_; uint8_t v_isShared_2852_; uint8_t v_isSharedCheck_2856_; 
lean_dec_ref(v_b_2810_);
lean_dec_ref(v___x_2808_);
lean_dec_ref(v_a_2807_);
lean_dec_ref(v___x_2806_);
lean_dec_ref(v_a_2805_);
lean_dec(v___x_2804_);
v_a_2849_ = lean_ctor_get(v___x_2830_, 0);
v_isSharedCheck_2856_ = !lean_is_exclusive(v___x_2830_);
if (v_isSharedCheck_2856_ == 0)
{
v___x_2851_ = v___x_2830_;
v_isShared_2852_ = v_isSharedCheck_2856_;
goto v_resetjp_2850_;
}
else
{
lean_inc(v_a_2849_);
lean_dec(v___x_2830_);
v___x_2851_ = lean_box(0);
v_isShared_2852_ = v_isSharedCheck_2856_;
goto v_resetjp_2850_;
}
v_resetjp_2850_:
{
lean_object* v___x_2854_; 
if (v_isShared_2852_ == 0)
{
v___x_2854_ = v___x_2851_;
goto v_reusejp_2853_;
}
else
{
lean_object* v_reuseFailAlloc_2855_; 
v_reuseFailAlloc_2855_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2855_, 0, v_a_2849_);
v___x_2854_ = v_reuseFailAlloc_2855_;
goto v_reusejp_2853_;
}
v_reusejp_2853_:
{
return v___x_2854_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___redArg___boxed(lean_object* v_upperBound_2857_, lean_object* v___x_2858_, lean_object* v___x_2859_, lean_object* v_a_2860_, lean_object* v___x_2861_, lean_object* v_a_2862_, lean_object* v___x_2863_, lean_object* v_a_2864_, lean_object* v_b_2865_, lean_object* v___y_2866_, lean_object* v___y_2867_, lean_object* v___y_2868_, lean_object* v___y_2869_, lean_object* v___y_2870_, lean_object* v___y_2871_, lean_object* v___y_2872_){
_start:
{
lean_object* v_res_2873_; 
v_res_2873_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___redArg(v_upperBound_2857_, v___x_2858_, v___x_2859_, v_a_2860_, v___x_2861_, v_a_2862_, v___x_2863_, v_a_2864_, v_b_2865_, v___y_2866_, v___y_2867_, v___y_2868_, v___y_2869_, v___y_2870_, v___y_2871_);
lean_dec(v___y_2871_);
lean_dec_ref(v___y_2870_);
lean_dec(v___y_2869_);
lean_dec_ref(v___y_2868_);
lean_dec(v___y_2867_);
lean_dec_ref(v___y_2866_);
lean_dec(v_a_2864_);
lean_dec_ref(v___x_2858_);
lean_dec(v_upperBound_2857_);
return v_res_2873_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2(lean_object* v___x_2876_, uint8_t v_symBreak_2877_, lean_object* v_a_2878_, lean_object* v___x_2879_, lean_object* v___x_2880_, lean_object* v___x_2881_, lean_object* v___x_2882_, lean_object* v___x_2883_, lean_object* v___x_2884_, lean_object* v___x_2885_, lean_object* v___x_2886_, lean_object* v___x_2887_, lean_object* v_a_2888_, lean_object* v_a_2889_, lean_object* v___x_2890_, lean_object* v___x_2891_, lean_object* v_a_2892_, lean_object* v_a_2893_, lean_object* v_a_2894_, lean_object* v___f_2895_, lean_object* v___x_2896_, lean_object* v___x_2897_, lean_object* v___x_2898_, lean_object* v___x_2899_, lean_object* v___f_2900_, lean_object* v_____r_2901_, lean_object* v_facts_2902_, lean_object* v___y_2903_, lean_object* v___y_2904_, lean_object* v___y_2905_, lean_object* v___y_2906_, lean_object* v___y_2907_, lean_object* v___y_2908_){
_start:
{
lean_object* v___y_2911_; lean_object* v_facts_2916_; 
switch(v_symBreak_2877_)
{
case 1:
{
goto v___jp_2954_;
}
case 2:
{
goto v___jp_2954_;
}
default: 
{
lean_dec_ref(v___f_2900_);
v_facts_2916_ = v_facts_2902_;
goto v___jp_2915_;
}
}
v___jp_2910_:
{
lean_object* v___x_2912_; lean_object* v___x_2913_; lean_object* v___x_2914_; 
v___x_2912_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2912_, 0, v___y_2911_);
lean_ctor_set(v___x_2912_, 1, v___x_2876_);
v___x_2913_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2913_, 0, v___x_2912_);
v___x_2914_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2914_, 0, v___x_2913_);
return v___x_2914_;
}
v___jp_2915_:
{
if (v_symBreak_2877_ == 2)
{
uint8_t v___x_2917_; 
v___x_2917_ = lean_nat_dec_eq(v_a_2878_, v___x_2879_);
if (v___x_2917_ == 0)
{
lean_object* v___x_2918_; lean_object* v___x_2919_; lean_object* v___x_2920_; lean_object* v___x_2921_; lean_object* v___x_2922_; lean_object* v___x_2923_; lean_object* v___x_2924_; 
v___x_2918_ = ((lean_object*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__0));
v___x_2919_ = l_Lean_Name_mkStr6(v___x_2880_, v___x_2881_, v___x_2882_, v___x_2883_, v___x_2884_, v___x_2918_);
v___x_2920_ = l_Lean_mkConst(v___x_2919_, v___x_2885_);
lean_inc_ref(v___x_2890_);
v___x_2921_ = l_Lean_mkApp8(v___x_2920_, v___x_2886_, v___x_2887_, v_a_2888_, v_a_2889_, v___x_2890_, v___x_2891_, v_a_2892_, v_a_2893_);
lean_inc_ref(v_a_2894_);
v___x_2922_ = l_Lean_Expr_app___override(v_a_2894_, v___x_2890_);
lean_inc(v_a_2878_);
v___x_2923_ = lean_apply_1(v___f_2895_, v_a_2878_);
lean_inc_ref(v___x_2923_);
v___x_2924_ = l_Lean_Meta_mkLt(v___x_2922_, v___x_2923_, v___y_2905_, v___y_2906_, v___y_2907_, v___y_2908_);
if (lean_obj_tag(v___x_2924_) == 0)
{
lean_object* v_a_2925_; lean_object* v___x_2926_; lean_object* v___x_2927_; 
v_a_2925_ = lean_ctor_get(v___x_2924_, 0);
lean_inc(v_a_2925_);
lean_dec_ref_known(v___x_2924_, 1);
v___x_2926_ = lean_nat_add(v_a_2878_, v___x_2896_);
lean_dec(v_a_2878_);
v___x_2927_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___redArg(v___x_2897_, v___x_2898_, v___x_2899_, v_a_2894_, v___x_2923_, v_a_2925_, v___x_2921_, v___x_2926_, v_facts_2916_, v___y_2903_, v___y_2904_, v___y_2905_, v___y_2906_, v___y_2907_, v___y_2908_);
lean_dec(v___x_2926_);
if (lean_obj_tag(v___x_2927_) == 0)
{
lean_object* v_a_2928_; lean_object* v___x_2930_; uint8_t v_isShared_2931_; uint8_t v_isSharedCheck_2937_; 
v_a_2928_ = lean_ctor_get(v___x_2927_, 0);
v_isSharedCheck_2937_ = !lean_is_exclusive(v___x_2927_);
if (v_isSharedCheck_2937_ == 0)
{
v___x_2930_ = v___x_2927_;
v_isShared_2931_ = v_isSharedCheck_2937_;
goto v_resetjp_2929_;
}
else
{
lean_inc(v_a_2928_);
lean_dec(v___x_2927_);
v___x_2930_ = lean_box(0);
v_isShared_2931_ = v_isSharedCheck_2937_;
goto v_resetjp_2929_;
}
v_resetjp_2929_:
{
lean_object* v___x_2932_; lean_object* v___x_2933_; lean_object* v___x_2935_; 
v___x_2932_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2932_, 0, v_a_2928_);
lean_ctor_set(v___x_2932_, 1, v___x_2876_);
v___x_2933_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2933_, 0, v___x_2932_);
if (v_isShared_2931_ == 0)
{
lean_ctor_set(v___x_2930_, 0, v___x_2933_);
v___x_2935_ = v___x_2930_;
goto v_reusejp_2934_;
}
else
{
lean_object* v_reuseFailAlloc_2936_; 
v_reuseFailAlloc_2936_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2936_, 0, v___x_2933_);
v___x_2935_ = v_reuseFailAlloc_2936_;
goto v_reusejp_2934_;
}
v_reusejp_2934_:
{
return v___x_2935_;
}
}
}
else
{
lean_object* v_a_2938_; lean_object* v___x_2940_; uint8_t v_isShared_2941_; uint8_t v_isSharedCheck_2945_; 
lean_dec_ref(v___x_2876_);
v_a_2938_ = lean_ctor_get(v___x_2927_, 0);
v_isSharedCheck_2945_ = !lean_is_exclusive(v___x_2927_);
if (v_isSharedCheck_2945_ == 0)
{
v___x_2940_ = v___x_2927_;
v_isShared_2941_ = v_isSharedCheck_2945_;
goto v_resetjp_2939_;
}
else
{
lean_inc(v_a_2938_);
lean_dec(v___x_2927_);
v___x_2940_ = lean_box(0);
v_isShared_2941_ = v_isSharedCheck_2945_;
goto v_resetjp_2939_;
}
v_resetjp_2939_:
{
lean_object* v___x_2943_; 
if (v_isShared_2941_ == 0)
{
v___x_2943_ = v___x_2940_;
goto v_reusejp_2942_;
}
else
{
lean_object* v_reuseFailAlloc_2944_; 
v_reuseFailAlloc_2944_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2944_, 0, v_a_2938_);
v___x_2943_ = v_reuseFailAlloc_2944_;
goto v_reusejp_2942_;
}
v_reusejp_2942_:
{
return v___x_2943_;
}
}
}
}
else
{
lean_object* v_a_2946_; lean_object* v___x_2948_; uint8_t v_isShared_2949_; uint8_t v_isSharedCheck_2953_; 
lean_dec_ref(v___x_2923_);
lean_dec_ref(v___x_2921_);
lean_dec_ref(v_facts_2916_);
lean_dec(v___x_2899_);
lean_dec_ref(v_a_2894_);
lean_dec(v_a_2878_);
lean_dec_ref(v___x_2876_);
v_a_2946_ = lean_ctor_get(v___x_2924_, 0);
v_isSharedCheck_2953_ = !lean_is_exclusive(v___x_2924_);
if (v_isSharedCheck_2953_ == 0)
{
v___x_2948_ = v___x_2924_;
v_isShared_2949_ = v_isSharedCheck_2953_;
goto v_resetjp_2947_;
}
else
{
lean_inc(v_a_2946_);
lean_dec(v___x_2924_);
v___x_2948_ = lean_box(0);
v_isShared_2949_ = v_isSharedCheck_2953_;
goto v_resetjp_2947_;
}
v_resetjp_2947_:
{
lean_object* v___x_2951_; 
if (v_isShared_2949_ == 0)
{
v___x_2951_ = v___x_2948_;
goto v_reusejp_2950_;
}
else
{
lean_object* v_reuseFailAlloc_2952_; 
v_reuseFailAlloc_2952_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2952_, 0, v_a_2946_);
v___x_2951_ = v_reuseFailAlloc_2952_;
goto v_reusejp_2950_;
}
v_reusejp_2950_:
{
return v___x_2951_;
}
}
}
}
else
{
lean_dec(v___x_2899_);
lean_dec_ref(v___f_2895_);
lean_dec_ref(v_a_2894_);
lean_dec_ref(v_a_2893_);
lean_dec_ref(v_a_2892_);
lean_dec_ref(v___x_2891_);
lean_dec_ref(v___x_2890_);
lean_dec_ref(v_a_2889_);
lean_dec_ref(v_a_2888_);
lean_dec_ref(v___x_2887_);
lean_dec_ref(v___x_2886_);
lean_dec(v___x_2885_);
lean_dec_ref(v___x_2884_);
lean_dec_ref(v___x_2883_);
lean_dec_ref(v___x_2882_);
lean_dec_ref(v___x_2881_);
lean_dec_ref(v___x_2880_);
lean_dec(v_a_2878_);
v___y_2911_ = v_facts_2916_;
goto v___jp_2910_;
}
}
else
{
lean_dec(v___x_2899_);
lean_dec_ref(v___f_2895_);
lean_dec_ref(v_a_2894_);
lean_dec_ref(v_a_2893_);
lean_dec_ref(v_a_2892_);
lean_dec_ref(v___x_2891_);
lean_dec_ref(v___x_2890_);
lean_dec_ref(v_a_2889_);
lean_dec_ref(v_a_2888_);
lean_dec_ref(v___x_2887_);
lean_dec_ref(v___x_2886_);
lean_dec(v___x_2885_);
lean_dec_ref(v___x_2884_);
lean_dec_ref(v___x_2883_);
lean_dec_ref(v___x_2882_);
lean_dec_ref(v___x_2881_);
lean_dec_ref(v___x_2880_);
lean_dec(v_a_2878_);
v___y_2911_ = v_facts_2916_;
goto v___jp_2910_;
}
}
v___jp_2954_:
{
lean_object* v___x_2955_; lean_object* v___x_2956_; lean_object* v___x_2957_; 
lean_inc_ref(v___x_2890_);
lean_inc_ref(v_a_2894_);
v___x_2955_ = l_Lean_Expr_app___override(v_a_2894_, v___x_2890_);
lean_inc_ref(v___f_2895_);
lean_inc(v_a_2878_);
v___x_2956_ = lean_apply_1(v___f_2895_, v_a_2878_);
v___x_2957_ = l_Lean_Meta_mkLE(v___x_2955_, v___x_2956_, v___y_2905_, v___y_2906_, v___y_2907_, v___y_2908_);
if (lean_obj_tag(v___x_2957_) == 0)
{
lean_object* v_a_2958_; lean_object* v___x_2959_; 
v_a_2958_ = lean_ctor_get(v___x_2957_, 0);
lean_inc(v_a_2958_);
lean_dec_ref_known(v___x_2957_, 1);
v___x_2959_ = l_Lean_Meta_Sym_shareCommonInc(v_a_2958_, v___y_2903_, v___y_2904_, v___y_2905_, v___y_2906_, v___y_2907_, v___y_2908_);
if (lean_obj_tag(v___x_2959_) == 0)
{
lean_object* v_a_2960_; lean_object* v___x_2961_; lean_object* v___x_2962_; lean_object* v___x_2963_; lean_object* v___x_2964_; lean_object* v___x_2965_; lean_object* v___x_2966_; 
v_a_2960_ = lean_ctor_get(v___x_2959_, 0);
lean_inc(v_a_2960_);
lean_dec_ref_known(v___x_2959_, 1);
v___x_2961_ = ((lean_object*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___closed__1));
lean_inc_ref(v___x_2884_);
lean_inc_ref(v___x_2883_);
lean_inc_ref(v___x_2882_);
lean_inc_ref(v___x_2881_);
lean_inc_ref(v___x_2880_);
v___x_2962_ = l_Lean_Name_mkStr6(v___x_2880_, v___x_2881_, v___x_2882_, v___x_2883_, v___x_2884_, v___x_2961_);
lean_inc(v___x_2885_);
v___x_2963_ = l_Lean_mkConst(v___x_2962_, v___x_2885_);
lean_inc_ref(v_a_2893_);
lean_inc_ref(v_a_2892_);
lean_inc_ref(v___x_2891_);
lean_inc_ref(v___x_2890_);
lean_inc_ref(v_a_2889_);
lean_inc_ref(v_a_2888_);
lean_inc_ref(v___x_2887_);
lean_inc_ref(v___x_2886_);
v___x_2964_ = l_Lean_mkApp8(v___x_2963_, v___x_2886_, v___x_2887_, v_a_2888_, v_a_2889_, v___x_2890_, v___x_2891_, v_a_2892_, v_a_2893_);
v___x_2965_ = lean_apply_2(v___f_2900_, v_a_2960_, v___x_2964_);
v___x_2966_ = lean_array_push(v_facts_2902_, v___x_2965_);
v_facts_2916_ = v___x_2966_;
goto v___jp_2915_;
}
else
{
lean_object* v_a_2967_; lean_object* v___x_2969_; uint8_t v_isShared_2970_; uint8_t v_isSharedCheck_2974_; 
lean_dec_ref(v_facts_2902_);
lean_dec_ref(v___f_2900_);
lean_dec(v___x_2899_);
lean_dec_ref(v___f_2895_);
lean_dec_ref(v_a_2894_);
lean_dec_ref(v_a_2893_);
lean_dec_ref(v_a_2892_);
lean_dec_ref(v___x_2891_);
lean_dec_ref(v___x_2890_);
lean_dec_ref(v_a_2889_);
lean_dec_ref(v_a_2888_);
lean_dec_ref(v___x_2887_);
lean_dec_ref(v___x_2886_);
lean_dec(v___x_2885_);
lean_dec_ref(v___x_2884_);
lean_dec_ref(v___x_2883_);
lean_dec_ref(v___x_2882_);
lean_dec_ref(v___x_2881_);
lean_dec_ref(v___x_2880_);
lean_dec(v_a_2878_);
lean_dec_ref(v___x_2876_);
v_a_2967_ = lean_ctor_get(v___x_2959_, 0);
v_isSharedCheck_2974_ = !lean_is_exclusive(v___x_2959_);
if (v_isSharedCheck_2974_ == 0)
{
v___x_2969_ = v___x_2959_;
v_isShared_2970_ = v_isSharedCheck_2974_;
goto v_resetjp_2968_;
}
else
{
lean_inc(v_a_2967_);
lean_dec(v___x_2959_);
v___x_2969_ = lean_box(0);
v_isShared_2970_ = v_isSharedCheck_2974_;
goto v_resetjp_2968_;
}
v_resetjp_2968_:
{
lean_object* v___x_2972_; 
if (v_isShared_2970_ == 0)
{
v___x_2972_ = v___x_2969_;
goto v_reusejp_2971_;
}
else
{
lean_object* v_reuseFailAlloc_2973_; 
v_reuseFailAlloc_2973_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2973_, 0, v_a_2967_);
v___x_2972_ = v_reuseFailAlloc_2973_;
goto v_reusejp_2971_;
}
v_reusejp_2971_:
{
return v___x_2972_;
}
}
}
}
else
{
lean_object* v_a_2975_; lean_object* v___x_2977_; uint8_t v_isShared_2978_; uint8_t v_isSharedCheck_2982_; 
lean_dec_ref(v_facts_2902_);
lean_dec_ref(v___f_2900_);
lean_dec(v___x_2899_);
lean_dec_ref(v___f_2895_);
lean_dec_ref(v_a_2894_);
lean_dec_ref(v_a_2893_);
lean_dec_ref(v_a_2892_);
lean_dec_ref(v___x_2891_);
lean_dec_ref(v___x_2890_);
lean_dec_ref(v_a_2889_);
lean_dec_ref(v_a_2888_);
lean_dec_ref(v___x_2887_);
lean_dec_ref(v___x_2886_);
lean_dec(v___x_2885_);
lean_dec_ref(v___x_2884_);
lean_dec_ref(v___x_2883_);
lean_dec_ref(v___x_2882_);
lean_dec_ref(v___x_2881_);
lean_dec_ref(v___x_2880_);
lean_dec(v_a_2878_);
lean_dec_ref(v___x_2876_);
v_a_2975_ = lean_ctor_get(v___x_2957_, 0);
v_isSharedCheck_2982_ = !lean_is_exclusive(v___x_2957_);
if (v_isSharedCheck_2982_ == 0)
{
v___x_2977_ = v___x_2957_;
v_isShared_2978_ = v_isSharedCheck_2982_;
goto v_resetjp_2976_;
}
else
{
lean_inc(v_a_2975_);
lean_dec(v___x_2957_);
v___x_2977_ = lean_box(0);
v_isShared_2978_ = v_isSharedCheck_2982_;
goto v_resetjp_2976_;
}
v_resetjp_2976_:
{
lean_object* v___x_2980_; 
if (v_isShared_2978_ == 0)
{
v___x_2980_ = v___x_2977_;
goto v_reusejp_2979_;
}
else
{
lean_object* v_reuseFailAlloc_2981_; 
v_reuseFailAlloc_2981_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2981_, 0, v_a_2975_);
v___x_2980_ = v_reuseFailAlloc_2981_;
goto v_reusejp_2979_;
}
v_reusejp_2979_:
{
return v___x_2980_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2___boxed(lean_object** _args){
lean_object* v___x_2983_ = _args[0];
lean_object* v_symBreak_2984_ = _args[1];
lean_object* v_a_2985_ = _args[2];
lean_object* v___x_2986_ = _args[3];
lean_object* v___x_2987_ = _args[4];
lean_object* v___x_2988_ = _args[5];
lean_object* v___x_2989_ = _args[6];
lean_object* v___x_2990_ = _args[7];
lean_object* v___x_2991_ = _args[8];
lean_object* v___x_2992_ = _args[9];
lean_object* v___x_2993_ = _args[10];
lean_object* v___x_2994_ = _args[11];
lean_object* v_a_2995_ = _args[12];
lean_object* v_a_2996_ = _args[13];
lean_object* v___x_2997_ = _args[14];
lean_object* v___x_2998_ = _args[15];
lean_object* v_a_2999_ = _args[16];
lean_object* v_a_3000_ = _args[17];
lean_object* v_a_3001_ = _args[18];
lean_object* v___f_3002_ = _args[19];
lean_object* v___x_3003_ = _args[20];
lean_object* v___x_3004_ = _args[21];
lean_object* v___x_3005_ = _args[22];
lean_object* v___x_3006_ = _args[23];
lean_object* v___f_3007_ = _args[24];
lean_object* v_____r_3008_ = _args[25];
lean_object* v_facts_3009_ = _args[26];
lean_object* v___y_3010_ = _args[27];
lean_object* v___y_3011_ = _args[28];
lean_object* v___y_3012_ = _args[29];
lean_object* v___y_3013_ = _args[30];
lean_object* v___y_3014_ = _args[31];
lean_object* v___y_3015_ = _args[32];
lean_object* v___y_3016_ = _args[33];
_start:
{
uint8_t v_symBreak_boxed_3017_; lean_object* v_res_3018_; 
v_symBreak_boxed_3017_ = lean_unbox(v_symBreak_2984_);
v_res_3018_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2(v___x_2983_, v_symBreak_boxed_3017_, v_a_2985_, v___x_2986_, v___x_2987_, v___x_2988_, v___x_2989_, v___x_2990_, v___x_2991_, v___x_2992_, v___x_2993_, v___x_2994_, v_a_2995_, v_a_2996_, v___x_2997_, v___x_2998_, v_a_2999_, v_a_3000_, v_a_3001_, v___f_3002_, v___x_3003_, v___x_3004_, v___x_3005_, v___x_3006_, v___f_3007_, v_____r_3008_, v_facts_3009_, v___y_3010_, v___y_3011_, v___y_3012_, v___y_3013_, v___y_3014_, v___y_3015_);
lean_dec(v___y_3015_);
lean_dec_ref(v___y_3014_);
lean_dec(v___y_3013_);
lean_dec_ref(v___y_3012_);
lean_dec(v___y_3011_);
lean_dec_ref(v___y_3010_);
lean_dec_ref(v___x_3005_);
lean_dec(v___x_3004_);
lean_dec(v___x_3003_);
lean_dec(v___x_2986_);
return v_res_3018_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg(lean_object* v_upperBound_3036_, lean_object* v___x_3037_, lean_object* v___x_3038_, lean_object* v___x_3039_, lean_object* v___x_3040_, lean_object* v_a_3041_, uint8_t v_symBreak_3042_, lean_object* v___x_3043_, lean_object* v_a_3044_, lean_object* v_a_3045_, lean_object* v___x_3046_, lean_object* v___x_3047_, lean_object* v_a_3048_, lean_object* v_b_3049_, lean_object* v___y_3050_, lean_object* v___y_3051_, lean_object* v___y_3052_, lean_object* v___y_3053_, lean_object* v___y_3054_, lean_object* v___y_3055_){
_start:
{
uint8_t v___x_3057_; 
v___x_3057_ = lean_nat_dec_lt(v_a_3048_, v_upperBound_3036_);
if (v___x_3057_ == 0)
{
lean_object* v___x_3058_; 
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v___x_3058_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3058_, 0, v_b_3049_);
return v___x_3058_;
}
else
{
lean_object* v_fst_3059_; lean_object* v_snd_3060_; lean_object* v___f_3061_; lean_object* v___x_3062_; lean_object* v___x_3063_; lean_object* v___x_3064_; lean_object* v___x_3065_; lean_object* v___x_3066_; lean_object* v___x_3067_; lean_object* v___x_3068_; lean_object* v___f_3069_; lean_object* v___x_3070_; lean_object* v___y_3072_; lean_object* v___x_3093_; lean_object* v___x_3094_; lean_object* v___x_3095_; 
v_fst_3059_ = lean_ctor_get(v_b_3049_, 0);
lean_inc(v_fst_3059_);
v_snd_3060_ = lean_ctor_get(v_b_3049_, 1);
lean_inc(v_snd_3060_);
lean_dec_ref(v_b_3049_);
v___f_3061_ = ((lean_object*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__0));
v___x_3062_ = l_Lean_instInhabitedExpr;
v___x_3063_ = lean_unsigned_to_nat(0u);
v___x_3064_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__1));
v___x_3065_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__2));
v___x_3066_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__3));
v___x_3067_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__10));
v___x_3068_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__11));
lean_inc(v___x_3046_);
v___f_3069_ = lean_alloc_closure((void*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1___boxed), 3, 2);
lean_closure_set(v___f_3069_, 0, v___x_3046_);
lean_closure_set(v___f_3069_, 1, v___x_3068_);
v___x_3070_ = lean_unsigned_to_nat(1u);
v___x_3093_ = lean_array_get_borrowed(v___x_3062_, v___x_3037_, v_a_3048_);
lean_inc(v_a_3048_);
v___x_3094_ = l_Lean_mkNatLit(v_a_3048_);
lean_inc_ref(v___x_3038_);
lean_inc_ref(v___x_3094_);
v___x_3095_ = l_Lean_Meta_mkLt(v___x_3094_, v___x_3038_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
if (lean_obj_tag(v___x_3095_) == 0)
{
lean_object* v_a_3096_; lean_object* v___x_3097_; 
v_a_3096_ = lean_ctor_get(v___x_3095_, 0);
lean_inc(v_a_3096_);
lean_dec_ref_known(v___x_3095_, 1);
v___x_3097_ = l_Lean_Meta_mkDecideProof(v_a_3096_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
if (lean_obj_tag(v___x_3097_) == 0)
{
lean_object* v_a_3098_; lean_object* v___x_3099_; 
v_a_3098_ = lean_ctor_get(v___x_3097_, 0);
lean_inc(v_a_3098_);
lean_dec_ref_known(v___x_3097_, 1);
lean_inc(v___x_3093_);
v___x_3099_ = l_Lean_Meta_mkEqRefl(v___x_3093_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
if (lean_obj_tag(v___x_3099_) == 0)
{
lean_object* v_a_3100_; lean_object* v___x_3101_; lean_object* v___x_3102_; lean_object* v___x_3103_; lean_object* v___x_3104_; 
v_a_3100_ = lean_ctor_get(v___x_3099_, 0);
lean_inc(v_a_3100_);
lean_dec_ref_known(v___x_3099_, 1);
v___x_3101_ = ((lean_object*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__3));
v___x_3102_ = lean_mk_empty_array_with_capacity(v___x_3070_);
v___x_3103_ = lean_array_push(v___x_3102_, v_a_3100_);
v___x_3104_ = l_Lean_Meta_mkAppM(v___x_3101_, v___x_3103_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
if (lean_obj_tag(v___x_3104_) == 0)
{
lean_object* v_a_3105_; lean_object* v___x_3106_; lean_object* v___x_3107_; lean_object* v___x_3108_; lean_object* v___x_3109_; 
v_a_3105_ = lean_ctor_get(v___x_3104_, 0);
lean_inc_n(v_a_3105_, 2);
lean_dec_ref_known(v___x_3104_, 1);
v___x_3106_ = ((lean_object*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__5));
lean_inc(v___x_3039_);
v___x_3107_ = l_Lean_mkConst(v___x_3106_, v___x_3039_);
lean_inc_n(v___x_3093_, 2);
lean_inc(v_a_3098_);
lean_inc_ref(v___x_3094_);
lean_inc_ref(v_a_3041_);
lean_inc_ref(v___x_3040_);
v___x_3108_ = l_Lean_mkApp6(v___x_3107_, v___x_3040_, v_a_3041_, v___x_3094_, v_a_3098_, v___x_3093_, v_a_3105_);
lean_inc_ref(v___x_3108_);
v___x_3109_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified_spec__0___redArg(v_snd_3060_, v___x_3093_, v___x_3108_);
if (v_symBreak_3042_ == 0)
{
lean_object* v___x_3110_; lean_object* v___x_3111_; lean_object* v___x_3112_; lean_object* v___x_3113_; 
lean_inc(v___x_3093_);
lean_inc_ref(v_a_3045_);
v___x_3110_ = l_Lean_Expr_app___override(v_a_3045_, v___x_3093_);
v___x_3111_ = lean_array_get_size(v___x_3037_);
lean_inc(v___x_3046_);
v___x_3112_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__1(v___x_3046_, v___x_3068_, v___x_3111_);
v___x_3113_ = l_Lean_Meta_mkLt(v___x_3110_, v___x_3112_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
if (lean_obj_tag(v___x_3113_) == 0)
{
lean_object* v_a_3114_; lean_object* v___x_3115_; 
v_a_3114_ = lean_ctor_get(v___x_3113_, 0);
lean_inc(v_a_3114_);
lean_dec_ref_known(v___x_3113_, 1);
v___x_3115_ = l_Lean_Meta_Sym_shareCommonInc(v_a_3114_, v___y_3050_, v___y_3051_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
if (lean_obj_tag(v___x_3115_) == 0)
{
lean_object* v_a_3116_; lean_object* v___x_3117_; lean_object* v___x_3118_; lean_object* v___x_3119_; lean_object* v___x_3120_; lean_object* v___x_3121_; lean_object* v___x_3122_; lean_object* v___x_3123_; 
v_a_3116_ = lean_ctor_get(v___x_3115_, 0);
lean_inc(v_a_3116_);
lean_dec_ref_known(v___x_3115_, 1);
v___x_3117_ = ((lean_object*)(l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___closed__7));
lean_inc_n(v___x_3039_, 2);
v___x_3118_ = l_Lean_mkConst(v___x_3117_, v___x_3039_);
lean_inc_n(v___x_3093_, 2);
lean_inc_ref_n(v_a_3044_, 2);
lean_inc_ref_n(v_a_3041_, 2);
lean_inc_ref_n(v___x_3043_, 2);
lean_inc_ref_n(v___x_3040_, 2);
v___x_3119_ = l_Lean_mkApp6(v___x_3118_, v___x_3040_, v___x_3043_, v_a_3041_, v_a_3044_, v___x_3093_, v___x_3108_);
v___x_3120_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__0(v_a_3116_, v___x_3119_);
v___x_3121_ = lean_array_push(v_fst_3059_, v___x_3120_);
v___x_3122_ = lean_box(0);
lean_inc(v___x_3046_);
lean_inc_ref(v_a_3045_);
lean_inc(v_a_3048_);
v___x_3123_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2(v___x_3109_, v_symBreak_3042_, v_a_3048_, v___x_3063_, v___x_3064_, v___x_3065_, v___x_3066_, v___x_3067_, v___x_3068_, v___x_3039_, v___x_3040_, v___x_3043_, v_a_3041_, v_a_3044_, v___x_3093_, v___x_3094_, v_a_3098_, v_a_3105_, v_a_3045_, v___f_3069_, v___x_3070_, v___x_3047_, v___x_3037_, v___x_3046_, v___f_3061_, v___x_3122_, v___x_3121_, v___y_3050_, v___y_3051_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
v___y_3072_ = v___x_3123_;
goto v___jp_3071_;
}
else
{
lean_object* v_a_3124_; lean_object* v___x_3126_; uint8_t v_isShared_3127_; uint8_t v_isSharedCheck_3131_; 
lean_dec_ref(v___x_3109_);
lean_dec_ref(v___x_3108_);
lean_dec(v_a_3105_);
lean_dec(v_a_3098_);
lean_dec_ref(v___x_3094_);
lean_dec_ref(v___f_3069_);
lean_dec(v_fst_3059_);
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3124_ = lean_ctor_get(v___x_3115_, 0);
v_isSharedCheck_3131_ = !lean_is_exclusive(v___x_3115_);
if (v_isSharedCheck_3131_ == 0)
{
v___x_3126_ = v___x_3115_;
v_isShared_3127_ = v_isSharedCheck_3131_;
goto v_resetjp_3125_;
}
else
{
lean_inc(v_a_3124_);
lean_dec(v___x_3115_);
v___x_3126_ = lean_box(0);
v_isShared_3127_ = v_isSharedCheck_3131_;
goto v_resetjp_3125_;
}
v_resetjp_3125_:
{
lean_object* v___x_3129_; 
if (v_isShared_3127_ == 0)
{
v___x_3129_ = v___x_3126_;
goto v_reusejp_3128_;
}
else
{
lean_object* v_reuseFailAlloc_3130_; 
v_reuseFailAlloc_3130_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3130_, 0, v_a_3124_);
v___x_3129_ = v_reuseFailAlloc_3130_;
goto v_reusejp_3128_;
}
v_reusejp_3128_:
{
return v___x_3129_;
}
}
}
}
else
{
lean_object* v_a_3132_; lean_object* v___x_3134_; uint8_t v_isShared_3135_; uint8_t v_isSharedCheck_3139_; 
lean_dec_ref(v___x_3109_);
lean_dec_ref(v___x_3108_);
lean_dec(v_a_3105_);
lean_dec(v_a_3098_);
lean_dec_ref(v___x_3094_);
lean_dec_ref(v___f_3069_);
lean_dec(v_fst_3059_);
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3132_ = lean_ctor_get(v___x_3113_, 0);
v_isSharedCheck_3139_ = !lean_is_exclusive(v___x_3113_);
if (v_isSharedCheck_3139_ == 0)
{
v___x_3134_ = v___x_3113_;
v_isShared_3135_ = v_isSharedCheck_3139_;
goto v_resetjp_3133_;
}
else
{
lean_inc(v_a_3132_);
lean_dec(v___x_3113_);
v___x_3134_ = lean_box(0);
v_isShared_3135_ = v_isSharedCheck_3139_;
goto v_resetjp_3133_;
}
v_resetjp_3133_:
{
lean_object* v___x_3137_; 
if (v_isShared_3135_ == 0)
{
v___x_3137_ = v___x_3134_;
goto v_reusejp_3136_;
}
else
{
lean_object* v_reuseFailAlloc_3138_; 
v_reuseFailAlloc_3138_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3138_, 0, v_a_3132_);
v___x_3137_ = v_reuseFailAlloc_3138_;
goto v_reusejp_3136_;
}
v_reusejp_3136_:
{
return v___x_3137_;
}
}
}
}
else
{
lean_object* v___x_3140_; lean_object* v___x_3141_; 
lean_dec_ref(v___x_3108_);
v___x_3140_ = lean_box(0);
lean_inc(v___x_3046_);
lean_inc_ref(v_a_3045_);
lean_inc(v___x_3093_);
lean_inc_ref(v_a_3044_);
lean_inc_ref(v_a_3041_);
lean_inc_ref(v___x_3043_);
lean_inc_ref(v___x_3040_);
lean_inc(v___x_3039_);
lean_inc(v_a_3048_);
v___x_3141_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___lam__2(v___x_3109_, v_symBreak_3042_, v_a_3048_, v___x_3063_, v___x_3064_, v___x_3065_, v___x_3066_, v___x_3067_, v___x_3068_, v___x_3039_, v___x_3040_, v___x_3043_, v_a_3041_, v_a_3044_, v___x_3093_, v___x_3094_, v_a_3098_, v_a_3105_, v_a_3045_, v___f_3069_, v___x_3070_, v___x_3047_, v___x_3037_, v___x_3046_, v___f_3061_, v___x_3140_, v_fst_3059_, v___y_3050_, v___y_3051_, v___y_3052_, v___y_3053_, v___y_3054_, v___y_3055_);
v___y_3072_ = v___x_3141_;
goto v___jp_3071_;
}
}
else
{
lean_object* v_a_3142_; lean_object* v___x_3144_; uint8_t v_isShared_3145_; uint8_t v_isSharedCheck_3149_; 
lean_dec(v_a_3098_);
lean_dec_ref(v___x_3094_);
lean_dec_ref(v___f_3069_);
lean_dec(v_snd_3060_);
lean_dec(v_fst_3059_);
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3142_ = lean_ctor_get(v___x_3104_, 0);
v_isSharedCheck_3149_ = !lean_is_exclusive(v___x_3104_);
if (v_isSharedCheck_3149_ == 0)
{
v___x_3144_ = v___x_3104_;
v_isShared_3145_ = v_isSharedCheck_3149_;
goto v_resetjp_3143_;
}
else
{
lean_inc(v_a_3142_);
lean_dec(v___x_3104_);
v___x_3144_ = lean_box(0);
v_isShared_3145_ = v_isSharedCheck_3149_;
goto v_resetjp_3143_;
}
v_resetjp_3143_:
{
lean_object* v___x_3147_; 
if (v_isShared_3145_ == 0)
{
v___x_3147_ = v___x_3144_;
goto v_reusejp_3146_;
}
else
{
lean_object* v_reuseFailAlloc_3148_; 
v_reuseFailAlloc_3148_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3148_, 0, v_a_3142_);
v___x_3147_ = v_reuseFailAlloc_3148_;
goto v_reusejp_3146_;
}
v_reusejp_3146_:
{
return v___x_3147_;
}
}
}
}
else
{
lean_object* v_a_3150_; lean_object* v___x_3152_; uint8_t v_isShared_3153_; uint8_t v_isSharedCheck_3157_; 
lean_dec(v_a_3098_);
lean_dec_ref(v___x_3094_);
lean_dec_ref(v___f_3069_);
lean_dec(v_snd_3060_);
lean_dec(v_fst_3059_);
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3150_ = lean_ctor_get(v___x_3099_, 0);
v_isSharedCheck_3157_ = !lean_is_exclusive(v___x_3099_);
if (v_isSharedCheck_3157_ == 0)
{
v___x_3152_ = v___x_3099_;
v_isShared_3153_ = v_isSharedCheck_3157_;
goto v_resetjp_3151_;
}
else
{
lean_inc(v_a_3150_);
lean_dec(v___x_3099_);
v___x_3152_ = lean_box(0);
v_isShared_3153_ = v_isSharedCheck_3157_;
goto v_resetjp_3151_;
}
v_resetjp_3151_:
{
lean_object* v___x_3155_; 
if (v_isShared_3153_ == 0)
{
v___x_3155_ = v___x_3152_;
goto v_reusejp_3154_;
}
else
{
lean_object* v_reuseFailAlloc_3156_; 
v_reuseFailAlloc_3156_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3156_, 0, v_a_3150_);
v___x_3155_ = v_reuseFailAlloc_3156_;
goto v_reusejp_3154_;
}
v_reusejp_3154_:
{
return v___x_3155_;
}
}
}
}
else
{
lean_object* v_a_3158_; lean_object* v___x_3160_; uint8_t v_isShared_3161_; uint8_t v_isSharedCheck_3165_; 
lean_dec_ref(v___x_3094_);
lean_dec_ref(v___f_3069_);
lean_dec(v_snd_3060_);
lean_dec(v_fst_3059_);
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3158_ = lean_ctor_get(v___x_3097_, 0);
v_isSharedCheck_3165_ = !lean_is_exclusive(v___x_3097_);
if (v_isSharedCheck_3165_ == 0)
{
v___x_3160_ = v___x_3097_;
v_isShared_3161_ = v_isSharedCheck_3165_;
goto v_resetjp_3159_;
}
else
{
lean_inc(v_a_3158_);
lean_dec(v___x_3097_);
v___x_3160_ = lean_box(0);
v_isShared_3161_ = v_isSharedCheck_3165_;
goto v_resetjp_3159_;
}
v_resetjp_3159_:
{
lean_object* v___x_3163_; 
if (v_isShared_3161_ == 0)
{
v___x_3163_ = v___x_3160_;
goto v_reusejp_3162_;
}
else
{
lean_object* v_reuseFailAlloc_3164_; 
v_reuseFailAlloc_3164_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3164_, 0, v_a_3158_);
v___x_3163_ = v_reuseFailAlloc_3164_;
goto v_reusejp_3162_;
}
v_reusejp_3162_:
{
return v___x_3163_;
}
}
}
}
else
{
lean_object* v_a_3166_; lean_object* v___x_3168_; uint8_t v_isShared_3169_; uint8_t v_isSharedCheck_3173_; 
lean_dec_ref(v___x_3094_);
lean_dec_ref(v___f_3069_);
lean_dec(v_snd_3060_);
lean_dec(v_fst_3059_);
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3166_ = lean_ctor_get(v___x_3095_, 0);
v_isSharedCheck_3173_ = !lean_is_exclusive(v___x_3095_);
if (v_isSharedCheck_3173_ == 0)
{
v___x_3168_ = v___x_3095_;
v_isShared_3169_ = v_isSharedCheck_3173_;
goto v_resetjp_3167_;
}
else
{
lean_inc(v_a_3166_);
lean_dec(v___x_3095_);
v___x_3168_ = lean_box(0);
v_isShared_3169_ = v_isSharedCheck_3173_;
goto v_resetjp_3167_;
}
v_resetjp_3167_:
{
lean_object* v___x_3171_; 
if (v_isShared_3169_ == 0)
{
v___x_3171_ = v___x_3168_;
goto v_reusejp_3170_;
}
else
{
lean_object* v_reuseFailAlloc_3172_; 
v_reuseFailAlloc_3172_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3172_, 0, v_a_3166_);
v___x_3171_ = v_reuseFailAlloc_3172_;
goto v_reusejp_3170_;
}
v_reusejp_3170_:
{
return v___x_3171_;
}
}
}
v___jp_3071_:
{
if (lean_obj_tag(v___y_3072_) == 0)
{
lean_object* v_a_3073_; lean_object* v___x_3075_; uint8_t v_isShared_3076_; uint8_t v_isSharedCheck_3084_; 
v_a_3073_ = lean_ctor_get(v___y_3072_, 0);
v_isSharedCheck_3084_ = !lean_is_exclusive(v___y_3072_);
if (v_isSharedCheck_3084_ == 0)
{
v___x_3075_ = v___y_3072_;
v_isShared_3076_ = v_isSharedCheck_3084_;
goto v_resetjp_3074_;
}
else
{
lean_inc(v_a_3073_);
lean_dec(v___y_3072_);
v___x_3075_ = lean_box(0);
v_isShared_3076_ = v_isSharedCheck_3084_;
goto v_resetjp_3074_;
}
v_resetjp_3074_:
{
if (lean_obj_tag(v_a_3073_) == 0)
{
lean_object* v_a_3077_; lean_object* v___x_3079_; 
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3077_ = lean_ctor_get(v_a_3073_, 0);
lean_inc(v_a_3077_);
lean_dec_ref_known(v_a_3073_, 1);
if (v_isShared_3076_ == 0)
{
lean_ctor_set(v___x_3075_, 0, v_a_3077_);
v___x_3079_ = v___x_3075_;
goto v_reusejp_3078_;
}
else
{
lean_object* v_reuseFailAlloc_3080_; 
v_reuseFailAlloc_3080_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3080_, 0, v_a_3077_);
v___x_3079_ = v_reuseFailAlloc_3080_;
goto v_reusejp_3078_;
}
v_reusejp_3078_:
{
return v___x_3079_;
}
}
else
{
lean_object* v_a_3081_; lean_object* v___x_3082_; 
lean_del_object(v___x_3075_);
v_a_3081_ = lean_ctor_get(v_a_3073_, 0);
lean_inc(v_a_3081_);
lean_dec_ref_known(v_a_3073_, 1);
v___x_3082_ = lean_nat_add(v_a_3048_, v___x_3070_);
lean_dec(v_a_3048_);
v_a_3048_ = v___x_3082_;
v_b_3049_ = v_a_3081_;
goto _start;
}
}
}
else
{
lean_object* v_a_3085_; lean_object* v___x_3087_; uint8_t v_isShared_3088_; uint8_t v_isSharedCheck_3092_; 
lean_dec(v_a_3048_);
lean_dec(v___x_3046_);
lean_dec_ref(v_a_3045_);
lean_dec_ref(v_a_3044_);
lean_dec_ref(v___x_3043_);
lean_dec_ref(v_a_3041_);
lean_dec_ref(v___x_3040_);
lean_dec(v___x_3039_);
lean_dec_ref(v___x_3038_);
v_a_3085_ = lean_ctor_get(v___y_3072_, 0);
v_isSharedCheck_3092_ = !lean_is_exclusive(v___y_3072_);
if (v_isSharedCheck_3092_ == 0)
{
v___x_3087_ = v___y_3072_;
v_isShared_3088_ = v_isSharedCheck_3092_;
goto v_resetjp_3086_;
}
else
{
lean_inc(v_a_3085_);
lean_dec(v___y_3072_);
v___x_3087_ = lean_box(0);
v_isShared_3088_ = v_isSharedCheck_3092_;
goto v_resetjp_3086_;
}
v_resetjp_3086_:
{
lean_object* v___x_3090_; 
if (v_isShared_3088_ == 0)
{
v___x_3090_ = v___x_3087_;
goto v_reusejp_3089_;
}
else
{
lean_object* v_reuseFailAlloc_3091_; 
v_reuseFailAlloc_3091_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3091_, 0, v_a_3085_);
v___x_3090_ = v_reuseFailAlloc_3091_;
goto v_reusejp_3089_;
}
v_reusejp_3089_:
{
return v___x_3090_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg___boxed(lean_object** _args){
lean_object* v_upperBound_3174_ = _args[0];
lean_object* v___x_3175_ = _args[1];
lean_object* v___x_3176_ = _args[2];
lean_object* v___x_3177_ = _args[3];
lean_object* v___x_3178_ = _args[4];
lean_object* v_a_3179_ = _args[5];
lean_object* v_symBreak_3180_ = _args[6];
lean_object* v___x_3181_ = _args[7];
lean_object* v_a_3182_ = _args[8];
lean_object* v_a_3183_ = _args[9];
lean_object* v___x_3184_ = _args[10];
lean_object* v___x_3185_ = _args[11];
lean_object* v_a_3186_ = _args[12];
lean_object* v_b_3187_ = _args[13];
lean_object* v___y_3188_ = _args[14];
lean_object* v___y_3189_ = _args[15];
lean_object* v___y_3190_ = _args[16];
lean_object* v___y_3191_ = _args[17];
lean_object* v___y_3192_ = _args[18];
lean_object* v___y_3193_ = _args[19];
lean_object* v___y_3194_ = _args[20];
_start:
{
uint8_t v_symBreak_boxed_3195_; lean_object* v_res_3196_; 
v_symBreak_boxed_3195_ = lean_unbox(v_symBreak_3180_);
v_res_3196_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg(v_upperBound_3174_, v___x_3175_, v___x_3176_, v___x_3177_, v___x_3178_, v_a_3179_, v_symBreak_boxed_3195_, v___x_3181_, v_a_3182_, v_a_3183_, v___x_3184_, v___x_3185_, v_a_3186_, v_b_3187_, v___y_3188_, v___y_3189_, v___y_3190_, v___y_3191_, v___y_3192_, v___y_3193_);
lean_dec(v___y_3193_);
lean_dec_ref(v___y_3192_);
lean_dec(v___y_3191_);
lean_dec_ref(v___y_3190_);
lean_dec(v___y_3189_);
lean_dec_ref(v___y_3188_);
lean_dec(v___x_3185_);
lean_dec_ref(v___x_3175_);
lean_dec(v_upperBound_3174_);
return v_res_3196_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__2___redArg(lean_object* v_a_3197_, lean_object* v_b_3198_, lean_object* v_x_3199_){
_start:
{
if (lean_obj_tag(v_x_3199_) == 0)
{
lean_dec(v_b_3198_);
lean_dec(v_a_3197_);
return v_x_3199_;
}
else
{
lean_object* v_key_3200_; lean_object* v_value_3201_; lean_object* v_tail_3202_; lean_object* v___x_3204_; uint8_t v_isShared_3205_; uint8_t v_isSharedCheck_3214_; 
v_key_3200_ = lean_ctor_get(v_x_3199_, 0);
v_value_3201_ = lean_ctor_get(v_x_3199_, 1);
v_tail_3202_ = lean_ctor_get(v_x_3199_, 2);
v_isSharedCheck_3214_ = !lean_is_exclusive(v_x_3199_);
if (v_isSharedCheck_3214_ == 0)
{
v___x_3204_ = v_x_3199_;
v_isShared_3205_ = v_isSharedCheck_3214_;
goto v_resetjp_3203_;
}
else
{
lean_inc(v_tail_3202_);
lean_inc(v_value_3201_);
lean_inc(v_key_3200_);
lean_dec(v_x_3199_);
v___x_3204_ = lean_box(0);
v_isShared_3205_ = v_isSharedCheck_3214_;
goto v_resetjp_3203_;
}
v_resetjp_3203_:
{
uint8_t v___x_3206_; 
v___x_3206_ = lean_nat_dec_eq(v_key_3200_, v_a_3197_);
if (v___x_3206_ == 0)
{
lean_object* v___x_3207_; lean_object* v___x_3209_; 
v___x_3207_ = l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__2___redArg(v_a_3197_, v_b_3198_, v_tail_3202_);
if (v_isShared_3205_ == 0)
{
lean_ctor_set(v___x_3204_, 2, v___x_3207_);
v___x_3209_ = v___x_3204_;
goto v_reusejp_3208_;
}
else
{
lean_object* v_reuseFailAlloc_3210_; 
v_reuseFailAlloc_3210_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_3210_, 0, v_key_3200_);
lean_ctor_set(v_reuseFailAlloc_3210_, 1, v_value_3201_);
lean_ctor_set(v_reuseFailAlloc_3210_, 2, v___x_3207_);
v___x_3209_ = v_reuseFailAlloc_3210_;
goto v_reusejp_3208_;
}
v_reusejp_3208_:
{
return v___x_3209_;
}
}
else
{
lean_object* v___x_3212_; 
lean_dec(v_value_3201_);
lean_dec(v_key_3200_);
if (v_isShared_3205_ == 0)
{
lean_ctor_set(v___x_3204_, 1, v_b_3198_);
lean_ctor_set(v___x_3204_, 0, v_a_3197_);
v___x_3212_ = v___x_3204_;
goto v_reusejp_3211_;
}
else
{
lean_object* v_reuseFailAlloc_3213_; 
v_reuseFailAlloc_3213_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_3213_, 0, v_a_3197_);
lean_ctor_set(v_reuseFailAlloc_3213_, 1, v_b_3198_);
lean_ctor_set(v_reuseFailAlloc_3213_, 2, v_tail_3202_);
v___x_3212_ = v_reuseFailAlloc_3213_;
goto v_reusejp_3211_;
}
v_reusejp_3211_:
{
return v___x_3212_;
}
}
}
}
}
}
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___redArg(lean_object* v_a_3215_, lean_object* v_x_3216_){
_start:
{
if (lean_obj_tag(v_x_3216_) == 0)
{
uint8_t v___x_3217_; 
v___x_3217_ = 0;
return v___x_3217_;
}
else
{
lean_object* v_key_3218_; lean_object* v_tail_3219_; uint8_t v___x_3220_; 
v_key_3218_ = lean_ctor_get(v_x_3216_, 0);
v_tail_3219_ = lean_ctor_get(v_x_3216_, 2);
v___x_3220_ = lean_nat_dec_eq(v_key_3218_, v_a_3215_);
if (v___x_3220_ == 0)
{
v_x_3216_ = v_tail_3219_;
goto _start;
}
else
{
return v___x_3220_;
}
}
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___redArg___boxed(lean_object* v_a_3222_, lean_object* v_x_3223_){
_start:
{
uint8_t v_res_3224_; lean_object* v_r_3225_; 
v_res_3224_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___redArg(v_a_3222_, v_x_3223_);
lean_dec(v_x_3223_);
lean_dec(v_a_3222_);
v_r_3225_ = lean_box(v_res_3224_);
return v_r_3225_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2_spec__7___redArg(lean_object* v_x_3226_, lean_object* v_x_3227_){
_start:
{
if (lean_obj_tag(v_x_3227_) == 0)
{
return v_x_3226_;
}
else
{
lean_object* v_key_3228_; lean_object* v_value_3229_; lean_object* v_tail_3230_; lean_object* v___x_3232_; uint8_t v_isShared_3233_; uint8_t v_isSharedCheck_3253_; 
v_key_3228_ = lean_ctor_get(v_x_3227_, 0);
v_value_3229_ = lean_ctor_get(v_x_3227_, 1);
v_tail_3230_ = lean_ctor_get(v_x_3227_, 2);
v_isSharedCheck_3253_ = !lean_is_exclusive(v_x_3227_);
if (v_isSharedCheck_3253_ == 0)
{
v___x_3232_ = v_x_3227_;
v_isShared_3233_ = v_isSharedCheck_3253_;
goto v_resetjp_3231_;
}
else
{
lean_inc(v_tail_3230_);
lean_inc(v_value_3229_);
lean_inc(v_key_3228_);
lean_dec(v_x_3227_);
v___x_3232_ = lean_box(0);
v_isShared_3233_ = v_isSharedCheck_3253_;
goto v_resetjp_3231_;
}
v_resetjp_3231_:
{
lean_object* v___x_3234_; uint64_t v___x_3235_; uint64_t v___x_3236_; uint64_t v___x_3237_; uint64_t v_fold_3238_; uint64_t v___x_3239_; uint64_t v___x_3240_; uint64_t v___x_3241_; size_t v___x_3242_; size_t v___x_3243_; size_t v___x_3244_; size_t v___x_3245_; size_t v___x_3246_; lean_object* v___x_3247_; lean_object* v___x_3249_; 
v___x_3234_ = lean_array_get_size(v_x_3226_);
v___x_3235_ = l_Lean_Meta_Tactic_BVDecide_EPR_instHashableSortId_hash(v_key_3228_);
v___x_3236_ = 32ULL;
v___x_3237_ = lean_uint64_shift_right(v___x_3235_, v___x_3236_);
v_fold_3238_ = lean_uint64_xor(v___x_3235_, v___x_3237_);
v___x_3239_ = 16ULL;
v___x_3240_ = lean_uint64_shift_right(v_fold_3238_, v___x_3239_);
v___x_3241_ = lean_uint64_xor(v_fold_3238_, v___x_3240_);
v___x_3242_ = lean_uint64_to_usize(v___x_3241_);
v___x_3243_ = lean_usize_of_nat(v___x_3234_);
v___x_3244_ = ((size_t)1ULL);
v___x_3245_ = lean_usize_sub(v___x_3243_, v___x_3244_);
v___x_3246_ = lean_usize_land(v___x_3242_, v___x_3245_);
v___x_3247_ = lean_array_uget_borrowed(v_x_3226_, v___x_3246_);
lean_inc(v___x_3247_);
if (v_isShared_3233_ == 0)
{
lean_ctor_set(v___x_3232_, 2, v___x_3247_);
v___x_3249_ = v___x_3232_;
goto v_reusejp_3248_;
}
else
{
lean_object* v_reuseFailAlloc_3252_; 
v_reuseFailAlloc_3252_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_3252_, 0, v_key_3228_);
lean_ctor_set(v_reuseFailAlloc_3252_, 1, v_value_3229_);
lean_ctor_set(v_reuseFailAlloc_3252_, 2, v___x_3247_);
v___x_3249_ = v_reuseFailAlloc_3252_;
goto v_reusejp_3248_;
}
v_reusejp_3248_:
{
lean_object* v___x_3250_; 
v___x_3250_ = lean_array_uset(v_x_3226_, v___x_3246_, v___x_3249_);
v_x_3226_ = v___x_3250_;
v_x_3227_ = v_tail_3230_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2___redArg(lean_object* v_i_3254_, lean_object* v_source_3255_, lean_object* v_target_3256_){
_start:
{
lean_object* v___x_3257_; uint8_t v___x_3258_; 
v___x_3257_ = lean_array_get_size(v_source_3255_);
v___x_3258_ = lean_nat_dec_lt(v_i_3254_, v___x_3257_);
if (v___x_3258_ == 0)
{
lean_dec_ref(v_source_3255_);
lean_dec(v_i_3254_);
return v_target_3256_;
}
else
{
lean_object* v_es_3259_; lean_object* v___x_3260_; lean_object* v_source_3261_; lean_object* v_target_3262_; lean_object* v___x_3263_; lean_object* v___x_3264_; 
v_es_3259_ = lean_array_fget(v_source_3255_, v_i_3254_);
v___x_3260_ = lean_box(0);
v_source_3261_ = lean_array_fset(v_source_3255_, v_i_3254_, v___x_3260_);
v_target_3262_ = l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2_spec__7___redArg(v_target_3256_, v_es_3259_);
v___x_3263_ = lean_unsigned_to_nat(1u);
v___x_3264_ = lean_nat_add(v_i_3254_, v___x_3263_);
lean_dec(v_i_3254_);
v_i_3254_ = v___x_3264_;
v_source_3255_ = v_source_3261_;
v_target_3256_ = v_target_3262_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1___redArg(lean_object* v_data_3266_){
_start:
{
lean_object* v___x_3267_; lean_object* v___x_3268_; lean_object* v_nbuckets_3269_; lean_object* v___x_3270_; lean_object* v___x_3271_; lean_object* v___x_3272_; lean_object* v___x_3273_; lean_object* v___x_3274_; 
v___x_3267_ = lean_array_get_size(v_data_3266_);
v___x_3268_ = lean_unsigned_to_nat(2u);
v_nbuckets_3269_ = lean_nat_mul(v___x_3267_, v___x_3268_);
v___x_3270_ = lean_unsigned_to_nat(0u);
v___x_3271_ = lean_box(0);
v___x_3272_ = lean_mk_array(v_nbuckets_3269_, v___x_3271_);
v___x_3273_ = lean_array_propagate_mark(v_data_3266_, v___x_3272_);
v___x_3274_ = l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2___redArg(v___x_3270_, v_data_3266_, v___x_3273_);
return v___x_3274_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0___redArg(lean_object* v_m_3275_, lean_object* v_a_3276_, lean_object* v_b_3277_){
_start:
{
lean_object* v_size_3278_; lean_object* v_buckets_3279_; lean_object* v___x_3281_; uint8_t v_isShared_3282_; uint8_t v_isSharedCheck_3322_; 
v_size_3278_ = lean_ctor_get(v_m_3275_, 0);
v_buckets_3279_ = lean_ctor_get(v_m_3275_, 1);
v_isSharedCheck_3322_ = !lean_is_exclusive(v_m_3275_);
if (v_isSharedCheck_3322_ == 0)
{
v___x_3281_ = v_m_3275_;
v_isShared_3282_ = v_isSharedCheck_3322_;
goto v_resetjp_3280_;
}
else
{
lean_inc(v_buckets_3279_);
lean_inc(v_size_3278_);
lean_dec(v_m_3275_);
v___x_3281_ = lean_box(0);
v_isShared_3282_ = v_isSharedCheck_3322_;
goto v_resetjp_3280_;
}
v_resetjp_3280_:
{
lean_object* v___x_3283_; uint64_t v___x_3284_; uint64_t v___x_3285_; uint64_t v___x_3286_; uint64_t v_fold_3287_; uint64_t v___x_3288_; uint64_t v___x_3289_; uint64_t v___x_3290_; size_t v___x_3291_; size_t v___x_3292_; size_t v___x_3293_; size_t v___x_3294_; size_t v___x_3295_; lean_object* v_bkt_3296_; uint8_t v___x_3297_; 
v___x_3283_ = lean_array_get_size(v_buckets_3279_);
v___x_3284_ = l_Lean_Meta_Tactic_BVDecide_EPR_instHashableSortId_hash(v_a_3276_);
v___x_3285_ = 32ULL;
v___x_3286_ = lean_uint64_shift_right(v___x_3284_, v___x_3285_);
v_fold_3287_ = lean_uint64_xor(v___x_3284_, v___x_3286_);
v___x_3288_ = 16ULL;
v___x_3289_ = lean_uint64_shift_right(v_fold_3287_, v___x_3288_);
v___x_3290_ = lean_uint64_xor(v_fold_3287_, v___x_3289_);
v___x_3291_ = lean_uint64_to_usize(v___x_3290_);
v___x_3292_ = lean_usize_of_nat(v___x_3283_);
v___x_3293_ = ((size_t)1ULL);
v___x_3294_ = lean_usize_sub(v___x_3292_, v___x_3293_);
v___x_3295_ = lean_usize_land(v___x_3291_, v___x_3294_);
v_bkt_3296_ = lean_array_uget_borrowed(v_buckets_3279_, v___x_3295_);
v___x_3297_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___redArg(v_a_3276_, v_bkt_3296_);
if (v___x_3297_ == 0)
{
lean_object* v___x_3298_; lean_object* v_size_x27_3299_; lean_object* v___x_3300_; lean_object* v_buckets_x27_3301_; lean_object* v___x_3302_; lean_object* v___x_3303_; lean_object* v___x_3304_; lean_object* v___x_3305_; lean_object* v___x_3306_; uint8_t v___x_3307_; 
v___x_3298_ = lean_unsigned_to_nat(1u);
v_size_x27_3299_ = lean_nat_add(v_size_3278_, v___x_3298_);
lean_dec(v_size_3278_);
lean_inc(v_bkt_3296_);
v___x_3300_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v___x_3300_, 0, v_a_3276_);
lean_ctor_set(v___x_3300_, 1, v_b_3277_);
lean_ctor_set(v___x_3300_, 2, v_bkt_3296_);
v_buckets_x27_3301_ = lean_array_uset(v_buckets_3279_, v___x_3295_, v___x_3300_);
v___x_3302_ = lean_unsigned_to_nat(4u);
v___x_3303_ = lean_nat_mul(v_size_x27_3299_, v___x_3302_);
v___x_3304_ = lean_unsigned_to_nat(3u);
v___x_3305_ = lean_nat_div(v___x_3303_, v___x_3304_);
lean_dec(v___x_3303_);
v___x_3306_ = lean_array_get_size(v_buckets_x27_3301_);
v___x_3307_ = lean_nat_dec_le(v___x_3305_, v___x_3306_);
lean_dec(v___x_3305_);
if (v___x_3307_ == 0)
{
lean_object* v_val_3308_; lean_object* v___x_3310_; 
v_val_3308_ = l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1___redArg(v_buckets_x27_3301_);
if (v_isShared_3282_ == 0)
{
lean_ctor_set(v___x_3281_, 1, v_val_3308_);
lean_ctor_set(v___x_3281_, 0, v_size_x27_3299_);
v___x_3310_ = v___x_3281_;
goto v_reusejp_3309_;
}
else
{
lean_object* v_reuseFailAlloc_3311_; 
v_reuseFailAlloc_3311_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3311_, 0, v_size_x27_3299_);
lean_ctor_set(v_reuseFailAlloc_3311_, 1, v_val_3308_);
v___x_3310_ = v_reuseFailAlloc_3311_;
goto v_reusejp_3309_;
}
v_reusejp_3309_:
{
return v___x_3310_;
}
}
else
{
lean_object* v___x_3313_; 
if (v_isShared_3282_ == 0)
{
lean_ctor_set(v___x_3281_, 1, v_buckets_x27_3301_);
lean_ctor_set(v___x_3281_, 0, v_size_x27_3299_);
v___x_3313_ = v___x_3281_;
goto v_reusejp_3312_;
}
else
{
lean_object* v_reuseFailAlloc_3314_; 
v_reuseFailAlloc_3314_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3314_, 0, v_size_x27_3299_);
lean_ctor_set(v_reuseFailAlloc_3314_, 1, v_buckets_x27_3301_);
v___x_3313_ = v_reuseFailAlloc_3314_;
goto v_reusejp_3312_;
}
v_reusejp_3312_:
{
return v___x_3313_;
}
}
}
else
{
lean_object* v___x_3315_; lean_object* v_buckets_x27_3316_; lean_object* v___x_3317_; lean_object* v___x_3318_; lean_object* v___x_3320_; 
lean_inc(v_bkt_3296_);
v___x_3315_ = lean_box(0);
v_buckets_x27_3316_ = lean_array_uset(v_buckets_3279_, v___x_3295_, v___x_3315_);
v___x_3317_ = l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__2___redArg(v_a_3276_, v_b_3277_, v_bkt_3296_);
v___x_3318_ = lean_array_uset(v_buckets_x27_3316_, v___x_3295_, v___x_3317_);
if (v_isShared_3282_ == 0)
{
lean_ctor_set(v___x_3281_, 1, v___x_3318_);
v___x_3320_ = v___x_3281_;
goto v_reusejp_3319_;
}
else
{
lean_object* v_reuseFailAlloc_3321_; 
v_reuseFailAlloc_3321_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3321_, 0, v_size_3278_);
lean_ctor_set(v_reuseFailAlloc_3321_, 1, v___x_3318_);
v___x_3320_ = v_reuseFailAlloc_3321_;
goto v_reusejp_3319_;
}
v_reusejp_3319_:
{
return v___x_3320_;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3(uint8_t v_symBreak_3335_, lean_object* v_a_3336_, lean_object* v_a_3337_, lean_object* v___y_3338_, lean_object* v___y_3339_, lean_object* v___y_3340_, lean_object* v___y_3341_, lean_object* v___y_3342_, lean_object* v___y_3343_){
_start:
{
if (lean_obj_tag(v_a_3336_) == 0)
{
lean_object* v___x_3345_; lean_object* v___x_3346_; 
v___x_3345_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3345_, 0, v_a_3337_);
v___x_3346_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3346_, 0, v___x_3345_);
return v___x_3346_;
}
else
{
lean_object* v_value_3347_; lean_object* v_key_3348_; lean_object* v_tail_3349_; lean_object* v_fst_3350_; lean_object* v_snd_3351_; lean_object* v___x_3353_; uint8_t v_isShared_3354_; uint8_t v_isSharedCheck_3498_; 
v_value_3347_ = lean_ctor_get(v_a_3336_, 1);
lean_inc(v_value_3347_);
v_key_3348_ = lean_ctor_get(v_a_3336_, 0);
lean_inc(v_key_3348_);
v_tail_3349_ = lean_ctor_get(v_a_3336_, 2);
lean_inc(v_tail_3349_);
lean_dec_ref_known(v_a_3336_, 3);
v_fst_3350_ = lean_ctor_get(v_a_3337_, 0);
v_snd_3351_ = lean_ctor_get(v_a_3337_, 1);
v_isSharedCheck_3498_ = !lean_is_exclusive(v_a_3337_);
if (v_isSharedCheck_3498_ == 0)
{
v___x_3353_ = v_a_3337_;
v_isShared_3354_ = v_isSharedCheck_3498_;
goto v_resetjp_3352_;
}
else
{
lean_inc(v_snd_3351_);
lean_inc(v_fst_3350_);
lean_dec(v_a_3337_);
v___x_3353_ = lean_box(0);
v_isShared_3354_ = v_isSharedCheck_3498_;
goto v_resetjp_3352_;
}
v_resetjp_3352_:
{
lean_object* v_type_3355_; lean_object* v_level_3356_; lean_object* v_elements_3357_; lean_object* v___x_3358_; lean_object* v___x_3359_; lean_object* v___x_3360_; lean_object* v___x_3361_; lean_object* v___x_3362_; lean_object* v___x_3363_; 
v_type_3355_ = lean_ctor_get(v_value_3347_, 0);
v_level_3356_ = lean_ctor_get(v_value_3347_, 1);
v_elements_3357_ = lean_ctor_get(v_value_3347_, 2);
v___x_3358_ = lean_array_get_size(v_elements_3357_);
v___x_3359_ = lean_nat_log2(v___x_3358_);
v___x_3360_ = lean_unsigned_to_nat(1u);
v___x_3361_ = lean_nat_add(v___x_3359_, v___x_3360_);
lean_dec(v___x_3359_);
lean_inc_ref(v_elements_3357_);
v___x_3362_ = lean_array_to_list(v_elements_3357_);
lean_inc_ref(v_type_3355_);
v___x_3363_ = l_Lean_Meta_mkListLit(v_type_3355_, v___x_3362_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3363_) == 0)
{
lean_object* v_a_3364_; lean_object* v___x_3365_; 
v_a_3364_ = lean_ctor_get(v___x_3363_, 0);
lean_inc(v_a_3364_);
lean_dec_ref_known(v___x_3363_, 1);
v___x_3365_ = l_Lean_Meta_Sym_shareCommonInc(v_a_3364_, v___y_3338_, v___y_3339_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3365_) == 0)
{
lean_object* v_a_3366_; lean_object* v___x_3367_; lean_object* v___x_3368_; lean_object* v___x_3369_; lean_object* v___x_3370_; 
v_a_3366_ = lean_ctor_get(v___x_3365_, 0);
lean_inc_n(v_a_3366_, 2);
lean_dec_ref_known(v___x_3365_, 1);
v___x_3367_ = ((lean_object*)(l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__1));
v___x_3368_ = lean_mk_empty_array_with_capacity(v___x_3360_);
v___x_3369_ = lean_array_push(v___x_3368_, v_a_3366_);
v___x_3370_ = l_Lean_Meta_mkAppM(v___x_3367_, v___x_3369_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3370_) == 0)
{
lean_object* v_a_3371_; lean_object* v___x_3372_; lean_object* v___x_3373_; lean_object* v___x_3374_; lean_object* v___x_3375_; 
v_a_3371_ = lean_ctor_get(v___x_3370_, 0);
lean_inc_n(v_a_3371_, 2);
lean_dec_ref_known(v___x_3370_, 1);
v___x_3372_ = lean_unsigned_to_nat(2u);
v___x_3373_ = lean_nat_pow(v___x_3372_, v___x_3361_);
v___x_3374_ = l_Lean_mkNatLit(v___x_3373_);
v___x_3375_ = l_Lean_Meta_mkLt(v_a_3371_, v___x_3374_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3375_) == 0)
{
lean_object* v_a_3376_; lean_object* v___x_3377_; 
v_a_3376_ = lean_ctor_get(v___x_3375_, 0);
lean_inc(v_a_3376_);
lean_dec_ref_known(v___x_3375_, 1);
v___x_3377_ = l_Lean_Meta_mkDecideProof(v_a_3376_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3377_) == 0)
{
lean_object* v_a_3378_; lean_object* v___x_3379_; lean_object* v___x_3380_; 
v_a_3378_ = lean_ctor_get(v___x_3377_, 0);
lean_inc(v_a_3378_);
lean_dec_ref_known(v___x_3377_, 1);
v___x_3379_ = l_Lean_mkNatLit(v___x_3358_);
lean_inc_ref(v___x_3379_);
v___x_3380_ = l_Lean_Meta_mkEq(v_a_3371_, v___x_3379_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3380_) == 0)
{
lean_object* v_a_3381_; lean_object* v___x_3382_; 
v_a_3381_ = lean_ctor_get(v___x_3380_, 0);
lean_inc(v_a_3381_);
lean_dec_ref_known(v___x_3380_, 1);
v___x_3382_ = l_Lean_Meta_mkDecideProof(v_a_3381_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3382_) == 0)
{
lean_object* v_a_3383_; lean_object* v___x_3384_; lean_object* v___x_3385_; lean_object* v___x_3386_; lean_object* v___x_3387_; lean_object* v___x_3388_; lean_object* v___x_3389_; lean_object* v___x_3390_; 
v_a_3383_ = lean_ctor_get(v___x_3382_, 0);
lean_inc(v_a_3383_);
lean_dec_ref_known(v___x_3382_, 1);
v___x_3384_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateAtom___closed__13));
v___x_3385_ = lean_box(0);
lean_inc(v_level_3356_);
v___x_3386_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_3386_, 0, v_level_3356_);
lean_ctor_set(v___x_3386_, 1, v___x_3385_);
lean_inc_ref(v___x_3386_);
v___x_3387_ = l_Lean_mkConst(v___x_3384_, v___x_3386_);
lean_inc(v___x_3361_);
v___x_3388_ = l_Lean_mkNatLit(v___x_3361_);
lean_inc(v_a_3378_);
lean_inc(v_a_3366_);
lean_inc_ref(v___x_3388_);
lean_inc_ref(v_type_3355_);
v___x_3389_ = l_Lean_mkApp4(v___x_3387_, v_type_3355_, v___x_3388_, v_a_3366_, v_a_3378_);
v___x_3390_ = l_Lean_Meta_Sym_shareCommonInc(v___x_3389_, v___y_3338_, v___y_3339_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3390_) == 0)
{
lean_object* v_a_3391_; lean_object* v___x_3392_; lean_object* v___x_3393_; lean_object* v___x_3394_; lean_object* v___x_3395_; lean_object* v___x_3396_; lean_object* v___x_3397_; lean_object* v___x_3398_; 
v_a_3391_ = lean_ctor_get(v___x_3390_, 0);
lean_inc(v_a_3391_);
lean_dec_ref_known(v___x_3390_, 1);
v___x_3392_ = ((lean_object*)(l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___closed__3));
lean_inc_ref(v___x_3386_);
v___x_3393_ = l_Lean_mkConst(v___x_3392_, v___x_3386_);
v___x_3394_ = l_Lean_instInhabitedExpr;
v___x_3395_ = lean_unsigned_to_nat(0u);
v___x_3396_ = lean_array_get_borrowed(v___x_3394_, v_elements_3357_, v___x_3395_);
lean_inc(v___x_3396_);
lean_inc(v_a_3366_);
lean_inc_ref(v___x_3388_);
lean_inc_ref(v_type_3355_);
v___x_3397_ = l_Lean_mkApp4(v___x_3393_, v_type_3355_, v___x_3388_, v_a_3366_, v___x_3396_);
v___x_3398_ = l_Lean_Meta_Sym_shareCommonInc(v___x_3397_, v___y_3338_, v___y_3339_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3398_) == 0)
{
lean_object* v_a_3399_; lean_object* v___x_3400_; lean_object* v___x_3402_; 
v_a_3399_ = lean_ctor_get(v___x_3398_, 0);
lean_inc(v_a_3399_);
lean_dec_ref_known(v___x_3398_, 1);
v___x_3400_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0);
if (v_isShared_3354_ == 0)
{
lean_ctor_set(v___x_3353_, 1, v___x_3400_);
lean_ctor_set(v___x_3353_, 0, v_snd_3351_);
v___x_3402_ = v___x_3353_;
goto v_reusejp_3401_;
}
else
{
lean_object* v_reuseFailAlloc_3425_; 
v_reuseFailAlloc_3425_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3425_, 0, v_snd_3351_);
lean_ctor_set(v_reuseFailAlloc_3425_, 1, v___x_3400_);
v___x_3402_ = v_reuseFailAlloc_3425_;
goto v_reusejp_3401_;
}
v_reusejp_3401_:
{
lean_object* v___x_3403_; 
lean_inc(v___x_3361_);
lean_inc(v_a_3391_);
lean_inc(v_a_3378_);
lean_inc(v_a_3366_);
lean_inc_ref(v_type_3355_);
v___x_3403_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg(v___x_3358_, v_elements_3357_, v___x_3379_, v___x_3386_, v_type_3355_, v_a_3366_, v_symBreak_3335_, v___x_3388_, v_a_3378_, v_a_3391_, v___x_3361_, v___x_3358_, v___x_3395_, v___x_3402_, v___y_3338_, v___y_3339_, v___y_3340_, v___y_3341_, v___y_3342_, v___y_3343_);
if (lean_obj_tag(v___x_3403_) == 0)
{
lean_object* v_a_3404_; lean_object* v_fst_3405_; lean_object* v_snd_3406_; lean_object* v___x_3408_; uint8_t v_isShared_3409_; uint8_t v_isSharedCheck_3416_; 
v_a_3404_ = lean_ctor_get(v___x_3403_, 0);
lean_inc(v_a_3404_);
lean_dec_ref_known(v___x_3403_, 1);
v_fst_3405_ = lean_ctor_get(v_a_3404_, 0);
v_snd_3406_ = lean_ctor_get(v_a_3404_, 1);
v_isSharedCheck_3416_ = !lean_is_exclusive(v_a_3404_);
if (v_isSharedCheck_3416_ == 0)
{
v___x_3408_ = v_a_3404_;
v_isShared_3409_ = v_isSharedCheck_3416_;
goto v_resetjp_3407_;
}
else
{
lean_inc(v_snd_3406_);
lean_inc(v_fst_3405_);
lean_dec(v_a_3404_);
v___x_3408_ = lean_box(0);
v_isShared_3409_ = v_isSharedCheck_3416_;
goto v_resetjp_3407_;
}
v_resetjp_3407_:
{
lean_object* v___x_3410_; lean_object* v___x_3411_; lean_object* v___x_3413_; 
v___x_3410_ = lean_alloc_ctor(0, 8, 0);
lean_ctor_set(v___x_3410_, 0, v_value_3347_);
lean_ctor_set(v___x_3410_, 1, v___x_3361_);
lean_ctor_set(v___x_3410_, 2, v_a_3391_);
lean_ctor_set(v___x_3410_, 3, v_a_3399_);
lean_ctor_set(v___x_3410_, 4, v_a_3366_);
lean_ctor_set(v___x_3410_, 5, v_a_3378_);
lean_ctor_set(v___x_3410_, 6, v_a_3383_);
lean_ctor_set(v___x_3410_, 7, v_snd_3406_);
v___x_3411_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0___redArg(v_fst_3350_, v_key_3348_, v___x_3410_);
if (v_isShared_3409_ == 0)
{
lean_ctor_set(v___x_3408_, 1, v_fst_3405_);
lean_ctor_set(v___x_3408_, 0, v___x_3411_);
v___x_3413_ = v___x_3408_;
goto v_reusejp_3412_;
}
else
{
lean_object* v_reuseFailAlloc_3415_; 
v_reuseFailAlloc_3415_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3415_, 0, v___x_3411_);
lean_ctor_set(v_reuseFailAlloc_3415_, 1, v_fst_3405_);
v___x_3413_ = v_reuseFailAlloc_3415_;
goto v_reusejp_3412_;
}
v_reusejp_3412_:
{
v_a_3336_ = v_tail_3349_;
v_a_3337_ = v___x_3413_;
goto _start;
}
}
}
else
{
lean_object* v_a_3417_; lean_object* v___x_3419_; uint8_t v_isShared_3420_; uint8_t v_isSharedCheck_3424_; 
lean_dec(v_a_3399_);
lean_dec(v_a_3391_);
lean_dec(v_a_3383_);
lean_dec(v_a_3378_);
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3417_ = lean_ctor_get(v___x_3403_, 0);
v_isSharedCheck_3424_ = !lean_is_exclusive(v___x_3403_);
if (v_isSharedCheck_3424_ == 0)
{
v___x_3419_ = v___x_3403_;
v_isShared_3420_ = v_isSharedCheck_3424_;
goto v_resetjp_3418_;
}
else
{
lean_inc(v_a_3417_);
lean_dec(v___x_3403_);
v___x_3419_ = lean_box(0);
v_isShared_3420_ = v_isSharedCheck_3424_;
goto v_resetjp_3418_;
}
v_resetjp_3418_:
{
lean_object* v___x_3422_; 
if (v_isShared_3420_ == 0)
{
v___x_3422_ = v___x_3419_;
goto v_reusejp_3421_;
}
else
{
lean_object* v_reuseFailAlloc_3423_; 
v_reuseFailAlloc_3423_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3423_, 0, v_a_3417_);
v___x_3422_ = v_reuseFailAlloc_3423_;
goto v_reusejp_3421_;
}
v_reusejp_3421_:
{
return v___x_3422_;
}
}
}
}
}
else
{
lean_object* v_a_3426_; lean_object* v___x_3428_; uint8_t v_isShared_3429_; uint8_t v_isSharedCheck_3433_; 
lean_dec(v_a_3391_);
lean_dec_ref(v___x_3388_);
lean_dec_ref_known(v___x_3386_, 2);
lean_dec(v_a_3383_);
lean_dec_ref(v___x_3379_);
lean_dec(v_a_3378_);
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3426_ = lean_ctor_get(v___x_3398_, 0);
v_isSharedCheck_3433_ = !lean_is_exclusive(v___x_3398_);
if (v_isSharedCheck_3433_ == 0)
{
v___x_3428_ = v___x_3398_;
v_isShared_3429_ = v_isSharedCheck_3433_;
goto v_resetjp_3427_;
}
else
{
lean_inc(v_a_3426_);
lean_dec(v___x_3398_);
v___x_3428_ = lean_box(0);
v_isShared_3429_ = v_isSharedCheck_3433_;
goto v_resetjp_3427_;
}
v_resetjp_3427_:
{
lean_object* v___x_3431_; 
if (v_isShared_3429_ == 0)
{
v___x_3431_ = v___x_3428_;
goto v_reusejp_3430_;
}
else
{
lean_object* v_reuseFailAlloc_3432_; 
v_reuseFailAlloc_3432_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3432_, 0, v_a_3426_);
v___x_3431_ = v_reuseFailAlloc_3432_;
goto v_reusejp_3430_;
}
v_reusejp_3430_:
{
return v___x_3431_;
}
}
}
}
else
{
lean_object* v_a_3434_; lean_object* v___x_3436_; uint8_t v_isShared_3437_; uint8_t v_isSharedCheck_3441_; 
lean_dec_ref(v___x_3388_);
lean_dec_ref_known(v___x_3386_, 2);
lean_dec(v_a_3383_);
lean_dec_ref(v___x_3379_);
lean_dec(v_a_3378_);
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3434_ = lean_ctor_get(v___x_3390_, 0);
v_isSharedCheck_3441_ = !lean_is_exclusive(v___x_3390_);
if (v_isSharedCheck_3441_ == 0)
{
v___x_3436_ = v___x_3390_;
v_isShared_3437_ = v_isSharedCheck_3441_;
goto v_resetjp_3435_;
}
else
{
lean_inc(v_a_3434_);
lean_dec(v___x_3390_);
v___x_3436_ = lean_box(0);
v_isShared_3437_ = v_isSharedCheck_3441_;
goto v_resetjp_3435_;
}
v_resetjp_3435_:
{
lean_object* v___x_3439_; 
if (v_isShared_3437_ == 0)
{
v___x_3439_ = v___x_3436_;
goto v_reusejp_3438_;
}
else
{
lean_object* v_reuseFailAlloc_3440_; 
v_reuseFailAlloc_3440_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3440_, 0, v_a_3434_);
v___x_3439_ = v_reuseFailAlloc_3440_;
goto v_reusejp_3438_;
}
v_reusejp_3438_:
{
return v___x_3439_;
}
}
}
}
else
{
lean_object* v_a_3442_; lean_object* v___x_3444_; uint8_t v_isShared_3445_; uint8_t v_isSharedCheck_3449_; 
lean_dec_ref(v___x_3379_);
lean_dec(v_a_3378_);
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3442_ = lean_ctor_get(v___x_3382_, 0);
v_isSharedCheck_3449_ = !lean_is_exclusive(v___x_3382_);
if (v_isSharedCheck_3449_ == 0)
{
v___x_3444_ = v___x_3382_;
v_isShared_3445_ = v_isSharedCheck_3449_;
goto v_resetjp_3443_;
}
else
{
lean_inc(v_a_3442_);
lean_dec(v___x_3382_);
v___x_3444_ = lean_box(0);
v_isShared_3445_ = v_isSharedCheck_3449_;
goto v_resetjp_3443_;
}
v_resetjp_3443_:
{
lean_object* v___x_3447_; 
if (v_isShared_3445_ == 0)
{
v___x_3447_ = v___x_3444_;
goto v_reusejp_3446_;
}
else
{
lean_object* v_reuseFailAlloc_3448_; 
v_reuseFailAlloc_3448_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3448_, 0, v_a_3442_);
v___x_3447_ = v_reuseFailAlloc_3448_;
goto v_reusejp_3446_;
}
v_reusejp_3446_:
{
return v___x_3447_;
}
}
}
}
else
{
lean_object* v_a_3450_; lean_object* v___x_3452_; uint8_t v_isShared_3453_; uint8_t v_isSharedCheck_3457_; 
lean_dec_ref(v___x_3379_);
lean_dec(v_a_3378_);
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3450_ = lean_ctor_get(v___x_3380_, 0);
v_isSharedCheck_3457_ = !lean_is_exclusive(v___x_3380_);
if (v_isSharedCheck_3457_ == 0)
{
v___x_3452_ = v___x_3380_;
v_isShared_3453_ = v_isSharedCheck_3457_;
goto v_resetjp_3451_;
}
else
{
lean_inc(v_a_3450_);
lean_dec(v___x_3380_);
v___x_3452_ = lean_box(0);
v_isShared_3453_ = v_isSharedCheck_3457_;
goto v_resetjp_3451_;
}
v_resetjp_3451_:
{
lean_object* v___x_3455_; 
if (v_isShared_3453_ == 0)
{
v___x_3455_ = v___x_3452_;
goto v_reusejp_3454_;
}
else
{
lean_object* v_reuseFailAlloc_3456_; 
v_reuseFailAlloc_3456_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3456_, 0, v_a_3450_);
v___x_3455_ = v_reuseFailAlloc_3456_;
goto v_reusejp_3454_;
}
v_reusejp_3454_:
{
return v___x_3455_;
}
}
}
}
else
{
lean_object* v_a_3458_; lean_object* v___x_3460_; uint8_t v_isShared_3461_; uint8_t v_isSharedCheck_3465_; 
lean_dec(v_a_3371_);
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3458_ = lean_ctor_get(v___x_3377_, 0);
v_isSharedCheck_3465_ = !lean_is_exclusive(v___x_3377_);
if (v_isSharedCheck_3465_ == 0)
{
v___x_3460_ = v___x_3377_;
v_isShared_3461_ = v_isSharedCheck_3465_;
goto v_resetjp_3459_;
}
else
{
lean_inc(v_a_3458_);
lean_dec(v___x_3377_);
v___x_3460_ = lean_box(0);
v_isShared_3461_ = v_isSharedCheck_3465_;
goto v_resetjp_3459_;
}
v_resetjp_3459_:
{
lean_object* v___x_3463_; 
if (v_isShared_3461_ == 0)
{
v___x_3463_ = v___x_3460_;
goto v_reusejp_3462_;
}
else
{
lean_object* v_reuseFailAlloc_3464_; 
v_reuseFailAlloc_3464_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3464_, 0, v_a_3458_);
v___x_3463_ = v_reuseFailAlloc_3464_;
goto v_reusejp_3462_;
}
v_reusejp_3462_:
{
return v___x_3463_;
}
}
}
}
else
{
lean_object* v_a_3466_; lean_object* v___x_3468_; uint8_t v_isShared_3469_; uint8_t v_isSharedCheck_3473_; 
lean_dec(v_a_3371_);
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3466_ = lean_ctor_get(v___x_3375_, 0);
v_isSharedCheck_3473_ = !lean_is_exclusive(v___x_3375_);
if (v_isSharedCheck_3473_ == 0)
{
v___x_3468_ = v___x_3375_;
v_isShared_3469_ = v_isSharedCheck_3473_;
goto v_resetjp_3467_;
}
else
{
lean_inc(v_a_3466_);
lean_dec(v___x_3375_);
v___x_3468_ = lean_box(0);
v_isShared_3469_ = v_isSharedCheck_3473_;
goto v_resetjp_3467_;
}
v_resetjp_3467_:
{
lean_object* v___x_3471_; 
if (v_isShared_3469_ == 0)
{
v___x_3471_ = v___x_3468_;
goto v_reusejp_3470_;
}
else
{
lean_object* v_reuseFailAlloc_3472_; 
v_reuseFailAlloc_3472_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3472_, 0, v_a_3466_);
v___x_3471_ = v_reuseFailAlloc_3472_;
goto v_reusejp_3470_;
}
v_reusejp_3470_:
{
return v___x_3471_;
}
}
}
}
else
{
lean_object* v_a_3474_; lean_object* v___x_3476_; uint8_t v_isShared_3477_; uint8_t v_isSharedCheck_3481_; 
lean_dec(v_a_3366_);
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3474_ = lean_ctor_get(v___x_3370_, 0);
v_isSharedCheck_3481_ = !lean_is_exclusive(v___x_3370_);
if (v_isSharedCheck_3481_ == 0)
{
v___x_3476_ = v___x_3370_;
v_isShared_3477_ = v_isSharedCheck_3481_;
goto v_resetjp_3475_;
}
else
{
lean_inc(v_a_3474_);
lean_dec(v___x_3370_);
v___x_3476_ = lean_box(0);
v_isShared_3477_ = v_isSharedCheck_3481_;
goto v_resetjp_3475_;
}
v_resetjp_3475_:
{
lean_object* v___x_3479_; 
if (v_isShared_3477_ == 0)
{
v___x_3479_ = v___x_3476_;
goto v_reusejp_3478_;
}
else
{
lean_object* v_reuseFailAlloc_3480_; 
v_reuseFailAlloc_3480_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3480_, 0, v_a_3474_);
v___x_3479_ = v_reuseFailAlloc_3480_;
goto v_reusejp_3478_;
}
v_reusejp_3478_:
{
return v___x_3479_;
}
}
}
}
else
{
lean_object* v_a_3482_; lean_object* v___x_3484_; uint8_t v_isShared_3485_; uint8_t v_isSharedCheck_3489_; 
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3482_ = lean_ctor_get(v___x_3365_, 0);
v_isSharedCheck_3489_ = !lean_is_exclusive(v___x_3365_);
if (v_isSharedCheck_3489_ == 0)
{
v___x_3484_ = v___x_3365_;
v_isShared_3485_ = v_isSharedCheck_3489_;
goto v_resetjp_3483_;
}
else
{
lean_inc(v_a_3482_);
lean_dec(v___x_3365_);
v___x_3484_ = lean_box(0);
v_isShared_3485_ = v_isSharedCheck_3489_;
goto v_resetjp_3483_;
}
v_resetjp_3483_:
{
lean_object* v___x_3487_; 
if (v_isShared_3485_ == 0)
{
v___x_3487_ = v___x_3484_;
goto v_reusejp_3486_;
}
else
{
lean_object* v_reuseFailAlloc_3488_; 
v_reuseFailAlloc_3488_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3488_, 0, v_a_3482_);
v___x_3487_ = v_reuseFailAlloc_3488_;
goto v_reusejp_3486_;
}
v_reusejp_3486_:
{
return v___x_3487_;
}
}
}
}
else
{
lean_object* v_a_3490_; lean_object* v___x_3492_; uint8_t v_isShared_3493_; uint8_t v_isSharedCheck_3497_; 
lean_dec(v___x_3361_);
lean_del_object(v___x_3353_);
lean_dec(v_snd_3351_);
lean_dec(v_fst_3350_);
lean_dec(v_tail_3349_);
lean_dec(v_key_3348_);
lean_dec(v_value_3347_);
v_a_3490_ = lean_ctor_get(v___x_3363_, 0);
v_isSharedCheck_3497_ = !lean_is_exclusive(v___x_3363_);
if (v_isSharedCheck_3497_ == 0)
{
v___x_3492_ = v___x_3363_;
v_isShared_3493_ = v_isSharedCheck_3497_;
goto v_resetjp_3491_;
}
else
{
lean_inc(v_a_3490_);
lean_dec(v___x_3363_);
v___x_3492_ = lean_box(0);
v_isShared_3493_ = v_isSharedCheck_3497_;
goto v_resetjp_3491_;
}
v_resetjp_3491_:
{
lean_object* v___x_3495_; 
if (v_isShared_3493_ == 0)
{
v___x_3495_ = v___x_3492_;
goto v_reusejp_3494_;
}
else
{
lean_object* v_reuseFailAlloc_3496_; 
v_reuseFailAlloc_3496_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3496_, 0, v_a_3490_);
v___x_3495_ = v_reuseFailAlloc_3496_;
goto v_reusejp_3494_;
}
v_reusejp_3494_:
{
return v___x_3495_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3___boxed(lean_object* v_symBreak_3499_, lean_object* v_a_3500_, lean_object* v_a_3501_, lean_object* v___y_3502_, lean_object* v___y_3503_, lean_object* v___y_3504_, lean_object* v___y_3505_, lean_object* v___y_3506_, lean_object* v___y_3507_, lean_object* v___y_3508_){
_start:
{
uint8_t v_symBreak_boxed_3509_; lean_object* v_res_3510_; 
v_symBreak_boxed_3509_ = lean_unbox(v_symBreak_3499_);
v_res_3510_ = l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3(v_symBreak_boxed_3509_, v_a_3500_, v_a_3501_, v___y_3502_, v___y_3503_, v___y_3504_, v___y_3505_, v___y_3506_, v___y_3507_);
lean_dec(v___y_3507_);
lean_dec_ref(v___y_3506_);
lean_dec(v___y_3505_);
lean_dec_ref(v___y_3504_);
lean_dec(v___y_3503_);
lean_dec_ref(v___y_3502_);
return v_res_3510_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__4(uint8_t v_symBreak_3511_, lean_object* v_as_3512_, size_t v_sz_3513_, size_t v_i_3514_, lean_object* v_b_3515_, lean_object* v___y_3516_, lean_object* v___y_3517_, lean_object* v___y_3518_, lean_object* v___y_3519_, lean_object* v___y_3520_, lean_object* v___y_3521_){
_start:
{
uint8_t v___x_3523_; 
v___x_3523_ = lean_usize_dec_lt(v_i_3514_, v_sz_3513_);
if (v___x_3523_ == 0)
{
lean_object* v___x_3524_; 
v___x_3524_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3524_, 0, v_b_3515_);
return v___x_3524_;
}
else
{
lean_object* v_a_3525_; lean_object* v___x_3526_; 
v_a_3525_ = lean_array_uget_borrowed(v_as_3512_, v_i_3514_);
lean_inc(v_a_3525_);
v___x_3526_ = l___private_Std_Data_DHashMap_Internal_AssocList_Basic_0__Std_DHashMap_Internal_AssocList_forInStep_go___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__3(v_symBreak_3511_, v_a_3525_, v_b_3515_, v___y_3516_, v___y_3517_, v___y_3518_, v___y_3519_, v___y_3520_, v___y_3521_);
if (lean_obj_tag(v___x_3526_) == 0)
{
lean_object* v_a_3527_; lean_object* v___x_3529_; uint8_t v_isShared_3530_; uint8_t v_isSharedCheck_3539_; 
v_a_3527_ = lean_ctor_get(v___x_3526_, 0);
v_isSharedCheck_3539_ = !lean_is_exclusive(v___x_3526_);
if (v_isSharedCheck_3539_ == 0)
{
v___x_3529_ = v___x_3526_;
v_isShared_3530_ = v_isSharedCheck_3539_;
goto v_resetjp_3528_;
}
else
{
lean_inc(v_a_3527_);
lean_dec(v___x_3526_);
v___x_3529_ = lean_box(0);
v_isShared_3530_ = v_isSharedCheck_3539_;
goto v_resetjp_3528_;
}
v_resetjp_3528_:
{
if (lean_obj_tag(v_a_3527_) == 0)
{
lean_object* v_a_3531_; lean_object* v___x_3533_; 
v_a_3531_ = lean_ctor_get(v_a_3527_, 0);
lean_inc(v_a_3531_);
lean_dec_ref_known(v_a_3527_, 1);
if (v_isShared_3530_ == 0)
{
lean_ctor_set(v___x_3529_, 0, v_a_3531_);
v___x_3533_ = v___x_3529_;
goto v_reusejp_3532_;
}
else
{
lean_object* v_reuseFailAlloc_3534_; 
v_reuseFailAlloc_3534_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3534_, 0, v_a_3531_);
v___x_3533_ = v_reuseFailAlloc_3534_;
goto v_reusejp_3532_;
}
v_reusejp_3532_:
{
return v___x_3533_;
}
}
else
{
lean_object* v_a_3535_; size_t v___x_3536_; size_t v___x_3537_; 
lean_del_object(v___x_3529_);
v_a_3535_ = lean_ctor_get(v_a_3527_, 0);
lean_inc(v_a_3535_);
lean_dec_ref_known(v_a_3527_, 1);
v___x_3536_ = ((size_t)1ULL);
v___x_3537_ = lean_usize_add(v_i_3514_, v___x_3536_);
v_i_3514_ = v___x_3537_;
v_b_3515_ = v_a_3535_;
goto _start;
}
}
}
else
{
lean_object* v_a_3540_; lean_object* v___x_3542_; uint8_t v_isShared_3543_; uint8_t v_isSharedCheck_3547_; 
v_a_3540_ = lean_ctor_get(v___x_3526_, 0);
v_isSharedCheck_3547_ = !lean_is_exclusive(v___x_3526_);
if (v_isSharedCheck_3547_ == 0)
{
v___x_3542_ = v___x_3526_;
v_isShared_3543_ = v_isSharedCheck_3547_;
goto v_resetjp_3541_;
}
else
{
lean_inc(v_a_3540_);
lean_dec(v___x_3526_);
v___x_3542_ = lean_box(0);
v_isShared_3543_ = v_isSharedCheck_3547_;
goto v_resetjp_3541_;
}
v_resetjp_3541_:
{
lean_object* v___x_3545_; 
if (v_isShared_3543_ == 0)
{
v___x_3545_ = v___x_3542_;
goto v_reusejp_3544_;
}
else
{
lean_object* v_reuseFailAlloc_3546_; 
v_reuseFailAlloc_3546_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3546_, 0, v_a_3540_);
v___x_3545_ = v_reuseFailAlloc_3546_;
goto v_reusejp_3544_;
}
v_reusejp_3544_:
{
return v___x_3545_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__4___boxed(lean_object* v_symBreak_3548_, lean_object* v_as_3549_, lean_object* v_sz_3550_, lean_object* v_i_3551_, lean_object* v_b_3552_, lean_object* v___y_3553_, lean_object* v___y_3554_, lean_object* v___y_3555_, lean_object* v___y_3556_, lean_object* v___y_3557_, lean_object* v___y_3558_, lean_object* v___y_3559_){
_start:
{
uint8_t v_symBreak_boxed_3560_; size_t v_sz_boxed_3561_; size_t v_i_boxed_3562_; lean_object* v_res_3563_; 
v_symBreak_boxed_3560_ = lean_unbox(v_symBreak_3548_);
v_sz_boxed_3561_ = lean_unbox_usize(v_sz_3550_);
lean_dec(v_sz_3550_);
v_i_boxed_3562_ = lean_unbox_usize(v_i_3551_);
lean_dec(v_i_3551_);
v_res_3563_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__4(v_symBreak_boxed_3560_, v_as_3549_, v_sz_boxed_3561_, v_i_boxed_3562_, v_b_3552_, v___y_3553_, v___y_3554_, v___y_3555_, v___y_3556_, v___y_3557_, v___y_3558_);
lean_dec(v___y_3558_);
lean_dec_ref(v___y_3557_);
lean_dec(v___y_3556_);
lean_dec_ref(v___y_3555_);
lean_dec(v___y_3554_);
lean_dec_ref(v___y_3553_);
lean_dec_ref(v_as_3549_);
return v_res_3563_;
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts(lean_object* v_sorts_3566_, uint8_t v_symBreak_3567_, lean_object* v_a_3568_, lean_object* v_a_3569_, lean_object* v_a_3570_, lean_object* v_a_3571_, lean_object* v_a_3572_, lean_object* v_a_3573_){
_start:
{
lean_object* v_size_3575_; lean_object* v_buckets_3576_; lean_object* v___x_3578_; uint8_t v_isShared_3579_; uint8_t v_isSharedCheck_3613_; 
v_size_3575_ = lean_ctor_get(v_sorts_3566_, 0);
v_buckets_3576_ = lean_ctor_get(v_sorts_3566_, 1);
v_isSharedCheck_3613_ = !lean_is_exclusive(v_sorts_3566_);
if (v_isSharedCheck_3613_ == 0)
{
v___x_3578_ = v_sorts_3566_;
v_isShared_3579_ = v_isSharedCheck_3613_;
goto v_resetjp_3577_;
}
else
{
lean_inc(v_buckets_3576_);
lean_inc(v_size_3575_);
lean_dec(v_sorts_3566_);
v___x_3578_ = lean_box(0);
v_isShared_3579_ = v_isSharedCheck_3613_;
goto v_resetjp_3577_;
}
v_resetjp_3577_:
{
lean_object* v___x_3580_; lean_object* v___x_3581_; lean_object* v___x_3582_; lean_object* v___x_3583_; lean_object* v___x_3584_; lean_object* v___x_3585_; lean_object* v___x_3586_; lean_object* v___x_3587_; lean_object* v_bvSortInfo_3589_; 
v___x_3580_ = lean_unsigned_to_nat(0u);
v___x_3581_ = lean_unsigned_to_nat(4u);
v___x_3582_ = lean_nat_mul(v_size_3575_, v___x_3581_);
lean_dec(v_size_3575_);
v___x_3583_ = lean_unsigned_to_nat(3u);
v___x_3584_ = lean_nat_div(v___x_3582_, v___x_3583_);
lean_dec(v___x_3582_);
v___x_3585_ = l_Nat_nextPowerOfTwo(v___x_3584_);
lean_dec(v___x_3584_);
v___x_3586_ = lean_box(0);
v___x_3587_ = lean_mk_array(v___x_3585_, v___x_3586_);
if (v_isShared_3579_ == 0)
{
lean_ctor_set(v___x_3578_, 1, v___x_3587_);
lean_ctor_set(v___x_3578_, 0, v___x_3580_);
v_bvSortInfo_3589_ = v___x_3578_;
goto v_reusejp_3588_;
}
else
{
lean_object* v_reuseFailAlloc_3612_; 
v_reuseFailAlloc_3612_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3612_, 0, v___x_3580_);
lean_ctor_set(v_reuseFailAlloc_3612_, 1, v___x_3587_);
v_bvSortInfo_3589_ = v_reuseFailAlloc_3612_;
goto v_reusejp_3588_;
}
v_reusejp_3588_:
{
lean_object* v_facts_3590_; lean_object* v___x_3591_; size_t v_sz_3592_; size_t v___x_3593_; lean_object* v___x_3594_; 
v_facts_3590_ = ((lean_object*)(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts___closed__0));
v___x_3591_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3591_, 0, v_bvSortInfo_3589_);
lean_ctor_set(v___x_3591_, 1, v_facts_3590_);
v_sz_3592_ = lean_array_size(v_buckets_3576_);
v___x_3593_ = ((size_t)0ULL);
v___x_3594_ = l___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__4(v_symBreak_3567_, v_buckets_3576_, v_sz_3592_, v___x_3593_, v___x_3591_, v_a_3568_, v_a_3569_, v_a_3570_, v_a_3571_, v_a_3572_, v_a_3573_);
lean_dec_ref(v_buckets_3576_);
if (lean_obj_tag(v___x_3594_) == 0)
{
lean_object* v_a_3595_; lean_object* v___x_3597_; uint8_t v_isShared_3598_; uint8_t v_isSharedCheck_3611_; 
v_a_3595_ = lean_ctor_get(v___x_3594_, 0);
v_isSharedCheck_3611_ = !lean_is_exclusive(v___x_3594_);
if (v_isSharedCheck_3611_ == 0)
{
v___x_3597_ = v___x_3594_;
v_isShared_3598_ = v_isSharedCheck_3611_;
goto v_resetjp_3596_;
}
else
{
lean_inc(v_a_3595_);
lean_dec(v___x_3594_);
v___x_3597_ = lean_box(0);
v_isShared_3598_ = v_isSharedCheck_3611_;
goto v_resetjp_3596_;
}
v_resetjp_3596_:
{
lean_object* v_fst_3599_; lean_object* v_snd_3600_; lean_object* v___x_3602_; uint8_t v_isShared_3603_; uint8_t v_isSharedCheck_3610_; 
v_fst_3599_ = lean_ctor_get(v_a_3595_, 0);
v_snd_3600_ = lean_ctor_get(v_a_3595_, 1);
v_isSharedCheck_3610_ = !lean_is_exclusive(v_a_3595_);
if (v_isSharedCheck_3610_ == 0)
{
v___x_3602_ = v_a_3595_;
v_isShared_3603_ = v_isSharedCheck_3610_;
goto v_resetjp_3601_;
}
else
{
lean_inc(v_snd_3600_);
lean_inc(v_fst_3599_);
lean_dec(v_a_3595_);
v___x_3602_ = lean_box(0);
v_isShared_3603_ = v_isSharedCheck_3610_;
goto v_resetjp_3601_;
}
v_resetjp_3601_:
{
lean_object* v___x_3605_; 
if (v_isShared_3603_ == 0)
{
v___x_3605_ = v___x_3602_;
goto v_reusejp_3604_;
}
else
{
lean_object* v_reuseFailAlloc_3609_; 
v_reuseFailAlloc_3609_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3609_, 0, v_fst_3599_);
lean_ctor_set(v_reuseFailAlloc_3609_, 1, v_snd_3600_);
v___x_3605_ = v_reuseFailAlloc_3609_;
goto v_reusejp_3604_;
}
v_reusejp_3604_:
{
lean_object* v___x_3607_; 
if (v_isShared_3598_ == 0)
{
lean_ctor_set(v___x_3597_, 0, v___x_3605_);
v___x_3607_ = v___x_3597_;
goto v_reusejp_3606_;
}
else
{
lean_object* v_reuseFailAlloc_3608_; 
v_reuseFailAlloc_3608_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3608_, 0, v___x_3605_);
v___x_3607_ = v_reuseFailAlloc_3608_;
goto v_reusejp_3606_;
}
v_reusejp_3606_:
{
return v___x_3607_;
}
}
}
}
}
else
{
return v___x_3594_;
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts___boxed(lean_object* v_sorts_3614_, lean_object* v_symBreak_3615_, lean_object* v_a_3616_, lean_object* v_a_3617_, lean_object* v_a_3618_, lean_object* v_a_3619_, lean_object* v_a_3620_, lean_object* v_a_3621_, lean_object* v_a_3622_){
_start:
{
uint8_t v_symBreak_boxed_3623_; lean_object* v_res_3624_; 
v_symBreak_boxed_3623_ = lean_unbox(v_symBreak_3615_);
v_res_3624_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts(v_sorts_3614_, v_symBreak_boxed_3623_, v_a_3616_, v_a_3617_, v_a_3618_, v_a_3619_, v_a_3620_, v_a_3621_);
lean_dec(v_a_3621_);
lean_dec_ref(v_a_3620_);
lean_dec(v_a_3619_);
lean_dec_ref(v_a_3618_);
lean_dec(v_a_3617_);
lean_dec_ref(v_a_3616_);
return v_res_3624_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0(lean_object* v_00_u03b2_3625_, lean_object* v_m_3626_, lean_object* v_a_3627_, lean_object* v_b_3628_){
_start:
{
lean_object* v___x_3629_; 
v___x_3629_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0___redArg(v_m_3626_, v_a_3627_, v_b_3628_);
return v___x_3629_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1(lean_object* v_upperBound_3630_, lean_object* v___x_3631_, lean_object* v___x_3632_, lean_object* v_a_3633_, lean_object* v___x_3634_, lean_object* v_a_3635_, lean_object* v___x_3636_, lean_object* v_inst_3637_, lean_object* v_R_3638_, lean_object* v_a_3639_, lean_object* v_b_3640_, lean_object* v_c_3641_, lean_object* v___y_3642_, lean_object* v___y_3643_, lean_object* v___y_3644_, lean_object* v___y_3645_, lean_object* v___y_3646_, lean_object* v___y_3647_){
_start:
{
lean_object* v___x_3649_; 
v___x_3649_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___redArg(v_upperBound_3630_, v___x_3631_, v___x_3632_, v_a_3633_, v___x_3634_, v_a_3635_, v___x_3636_, v_a_3639_, v_b_3640_, v___y_3642_, v___y_3643_, v___y_3644_, v___y_3645_, v___y_3646_, v___y_3647_);
return v___x_3649_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1___boxed(lean_object** _args){
lean_object* v_upperBound_3650_ = _args[0];
lean_object* v___x_3651_ = _args[1];
lean_object* v___x_3652_ = _args[2];
lean_object* v_a_3653_ = _args[3];
lean_object* v___x_3654_ = _args[4];
lean_object* v_a_3655_ = _args[5];
lean_object* v___x_3656_ = _args[6];
lean_object* v_inst_3657_ = _args[7];
lean_object* v_R_3658_ = _args[8];
lean_object* v_a_3659_ = _args[9];
lean_object* v_b_3660_ = _args[10];
lean_object* v_c_3661_ = _args[11];
lean_object* v___y_3662_ = _args[12];
lean_object* v___y_3663_ = _args[13];
lean_object* v___y_3664_ = _args[14];
lean_object* v___y_3665_ = _args[15];
lean_object* v___y_3666_ = _args[16];
lean_object* v___y_3667_ = _args[17];
lean_object* v___y_3668_ = _args[18];
_start:
{
lean_object* v_res_3669_; 
v_res_3669_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1(v_upperBound_3650_, v___x_3651_, v___x_3652_, v_a_3653_, v___x_3654_, v_a_3655_, v___x_3656_, v_inst_3657_, v_R_3658_, v_a_3659_, v_b_3660_, v_c_3661_, v___y_3662_, v___y_3663_, v___y_3664_, v___y_3665_, v___y_3666_, v___y_3667_);
lean_dec(v___y_3667_);
lean_dec_ref(v___y_3666_);
lean_dec(v___y_3665_);
lean_dec_ref(v___y_3664_);
lean_dec(v___y_3663_);
lean_dec_ref(v___y_3662_);
lean_dec(v_a_3659_);
lean_dec_ref(v___x_3651_);
lean_dec(v_upperBound_3650_);
return v_res_3669_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2(lean_object* v_upperBound_3670_, lean_object* v___x_3671_, lean_object* v___x_3672_, lean_object* v___x_3673_, lean_object* v___x_3674_, lean_object* v_a_3675_, uint8_t v_symBreak_3676_, lean_object* v___x_3677_, lean_object* v_a_3678_, lean_object* v_a_3679_, lean_object* v___x_3680_, lean_object* v___x_3681_, lean_object* v_inst_3682_, lean_object* v_R_3683_, lean_object* v_a_3684_, lean_object* v_b_3685_, lean_object* v_c_3686_, lean_object* v___y_3687_, lean_object* v___y_3688_, lean_object* v___y_3689_, lean_object* v___y_3690_, lean_object* v___y_3691_, lean_object* v___y_3692_){
_start:
{
lean_object* v___x_3694_; 
v___x_3694_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___redArg(v_upperBound_3670_, v___x_3671_, v___x_3672_, v___x_3673_, v___x_3674_, v_a_3675_, v_symBreak_3676_, v___x_3677_, v_a_3678_, v_a_3679_, v___x_3680_, v___x_3681_, v_a_3684_, v_b_3685_, v___y_3687_, v___y_3688_, v___y_3689_, v___y_3690_, v___y_3691_, v___y_3692_);
return v___x_3694_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2___boxed(lean_object** _args){
lean_object* v_upperBound_3695_ = _args[0];
lean_object* v___x_3696_ = _args[1];
lean_object* v___x_3697_ = _args[2];
lean_object* v___x_3698_ = _args[3];
lean_object* v___x_3699_ = _args[4];
lean_object* v_a_3700_ = _args[5];
lean_object* v_symBreak_3701_ = _args[6];
lean_object* v___x_3702_ = _args[7];
lean_object* v_a_3703_ = _args[8];
lean_object* v_a_3704_ = _args[9];
lean_object* v___x_3705_ = _args[10];
lean_object* v___x_3706_ = _args[11];
lean_object* v_inst_3707_ = _args[12];
lean_object* v_R_3708_ = _args[13];
lean_object* v_a_3709_ = _args[14];
lean_object* v_b_3710_ = _args[15];
lean_object* v_c_3711_ = _args[16];
lean_object* v___y_3712_ = _args[17];
lean_object* v___y_3713_ = _args[18];
lean_object* v___y_3714_ = _args[19];
lean_object* v___y_3715_ = _args[20];
lean_object* v___y_3716_ = _args[21];
lean_object* v___y_3717_ = _args[22];
lean_object* v___y_3718_ = _args[23];
_start:
{
uint8_t v_symBreak_boxed_3719_; lean_object* v_res_3720_; 
v_symBreak_boxed_3719_ = lean_unbox(v_symBreak_3701_);
v_res_3720_ = l_WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__2(v_upperBound_3695_, v___x_3696_, v___x_3697_, v___x_3698_, v___x_3699_, v_a_3700_, v_symBreak_boxed_3719_, v___x_3702_, v_a_3703_, v_a_3704_, v___x_3705_, v___x_3706_, v_inst_3707_, v_R_3708_, v_a_3709_, v_b_3710_, v_c_3711_, v___y_3712_, v___y_3713_, v___y_3714_, v___y_3715_, v___y_3716_, v___y_3717_);
lean_dec(v___y_3717_);
lean_dec_ref(v___y_3716_);
lean_dec(v___y_3715_);
lean_dec_ref(v___y_3714_);
lean_dec(v___y_3713_);
lean_dec_ref(v___y_3712_);
lean_dec(v___x_3706_);
lean_dec_ref(v___x_3696_);
lean_dec(v_upperBound_3695_);
return v_res_3720_;
}
}
LEAN_EXPORT uint8_t l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0(lean_object* v_00_u03b2_3721_, lean_object* v_a_3722_, lean_object* v_x_3723_){
_start:
{
uint8_t v___x_3724_; 
v___x_3724_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___redArg(v_a_3722_, v_x_3723_);
return v___x_3724_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0___boxed(lean_object* v_00_u03b2_3725_, lean_object* v_a_3726_, lean_object* v_x_3727_){
_start:
{
uint8_t v_res_3728_; lean_object* v_r_3729_; 
v_res_3728_ = l_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__0(v_00_u03b2_3725_, v_a_3726_, v_x_3727_);
lean_dec(v_x_3727_);
lean_dec(v_a_3726_);
v_r_3729_ = lean_box(v_res_3728_);
return v_r_3729_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1(lean_object* v_00_u03b2_3730_, lean_object* v_data_3731_){
_start:
{
lean_object* v___x_3732_; 
v___x_3732_ = l_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1___redArg(v_data_3731_);
return v___x_3732_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__2(lean_object* v_00_u03b2_3733_, lean_object* v_a_3734_, lean_object* v_b_3735_, lean_object* v_x_3736_){
_start:
{
lean_object* v___x_3737_; 
v___x_3737_ = l_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__2___redArg(v_a_3734_, v_b_3735_, v_x_3736_);
return v___x_3737_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4(lean_object* v_upperBound_3738_, lean_object* v___x_3739_, lean_object* v___x_3740_, lean_object* v_a_3741_, lean_object* v___x_3742_, lean_object* v_a_3743_, lean_object* v___x_3744_, lean_object* v_inst_3745_, lean_object* v_R_3746_, lean_object* v_a_3747_, lean_object* v_b_3748_, lean_object* v_c_3749_, lean_object* v___y_3750_, lean_object* v___y_3751_, lean_object* v___y_3752_, lean_object* v___y_3753_, lean_object* v___y_3754_, lean_object* v___y_3755_){
_start:
{
lean_object* v___x_3757_; 
v___x_3757_ = l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___redArg(v_upperBound_3738_, v___x_3739_, v___x_3740_, v_a_3741_, v___x_3742_, v_a_3743_, v___x_3744_, v_a_3747_, v_b_3748_, v___y_3750_, v___y_3751_, v___y_3752_, v___y_3753_, v___y_3754_, v___y_3755_);
return v___x_3757_;
}
}
LEAN_EXPORT lean_object* l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4___boxed(lean_object** _args){
lean_object* v_upperBound_3758_ = _args[0];
lean_object* v___x_3759_ = _args[1];
lean_object* v___x_3760_ = _args[2];
lean_object* v_a_3761_ = _args[3];
lean_object* v___x_3762_ = _args[4];
lean_object* v_a_3763_ = _args[5];
lean_object* v___x_3764_ = _args[6];
lean_object* v_inst_3765_ = _args[7];
lean_object* v_R_3766_ = _args[8];
lean_object* v_a_3767_ = _args[9];
lean_object* v_b_3768_ = _args[10];
lean_object* v_c_3769_ = _args[11];
lean_object* v___y_3770_ = _args[12];
lean_object* v___y_3771_ = _args[13];
lean_object* v___y_3772_ = _args[14];
lean_object* v___y_3773_ = _args[15];
lean_object* v___y_3774_ = _args[16];
lean_object* v___y_3775_ = _args[17];
lean_object* v___y_3776_ = _args[18];
_start:
{
lean_object* v_res_3777_; 
v_res_3777_ = l_WellFounded_opaqueFix_u2083___at___00WellFounded_opaqueFix_u2083___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__1_spec__4(v_upperBound_3758_, v___x_3759_, v___x_3760_, v_a_3761_, v___x_3762_, v_a_3763_, v___x_3764_, v_inst_3765_, v_R_3766_, v_a_3767_, v_b_3768_, v_c_3769_, v___y_3770_, v___y_3771_, v___y_3772_, v___y_3773_, v___y_3774_, v___y_3775_);
lean_dec(v___y_3775_);
lean_dec_ref(v___y_3774_);
lean_dec(v___y_3773_);
lean_dec_ref(v___y_3772_);
lean_dec(v___y_3771_);
lean_dec_ref(v___y_3770_);
lean_dec_ref(v___x_3759_);
lean_dec(v_upperBound_3758_);
return v_res_3777_;
}
}
LEAN_EXPORT lean_object* l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2(lean_object* v_00_u03b2_3778_, lean_object* v_i_3779_, lean_object* v_source_3780_, lean_object* v_target_3781_){
_start:
{
lean_object* v___x_3782_; 
v___x_3782_ = l___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2___redArg(v_i_3779_, v_source_3780_, v_target_3781_);
return v___x_3782_;
}
}
LEAN_EXPORT lean_object* l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2_spec__7(lean_object* v_00_u03b2_3783_, lean_object* v_x_3784_, lean_object* v_x_3785_){
_start:
{
lean_object* v___x_3786_; 
v___x_3786_ = l_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00__private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts_spec__0_spec__1_spec__2_spec__7___redArg(v_x_3784_, v_x_3785_);
return v___x_3786_;
}
}
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___lam__0(lean_object* v_x_3787_, lean_object* v___y_3788_, lean_object* v___y_3789_, lean_object* v___y_3790_, lean_object* v___y_3791_, lean_object* v___y_3792_, lean_object* v___y_3793_){
_start:
{
lean_object* v___x_3795_; 
lean_inc(v___y_3789_);
lean_inc_ref(v___y_3788_);
v___x_3795_ = lean_apply_7(v_x_3787_, v___y_3788_, v___y_3789_, v___y_3790_, v___y_3791_, v___y_3792_, v___y_3793_, lean_box(0));
return v___x_3795_;
}
}
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___lam__0___boxed(lean_object* v_x_3796_, lean_object* v___y_3797_, lean_object* v___y_3798_, lean_object* v___y_3799_, lean_object* v___y_3800_, lean_object* v___y_3801_, lean_object* v___y_3802_, lean_object* v___y_3803_){
_start:
{
lean_object* v_res_3804_; 
v_res_3804_ = l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___lam__0(v_x_3796_, v___y_3797_, v___y_3798_, v___y_3799_, v___y_3800_, v___y_3801_, v___y_3802_);
lean_dec(v___y_3798_);
lean_dec_ref(v___y_3797_);
return v_res_3804_;
}
}
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg(lean_object* v_mvarId_3805_, lean_object* v_x_3806_, lean_object* v___y_3807_, lean_object* v___y_3808_, lean_object* v___y_3809_, lean_object* v___y_3810_, lean_object* v___y_3811_, lean_object* v___y_3812_){
_start:
{
lean_object* v___f_3814_; lean_object* v___x_3815_; 
lean_inc(v___y_3808_);
lean_inc_ref(v___y_3807_);
v___f_3814_ = lean_alloc_closure((void*)(l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___lam__0___boxed), 8, 3);
lean_closure_set(v___f_3814_, 0, v_x_3806_);
lean_closure_set(v___f_3814_, 1, v___y_3807_);
lean_closure_set(v___f_3814_, 2, v___y_3808_);
v___x_3815_ = l___private_Lean_Meta_Basic_0__Lean_Meta_withMVarContextImp(lean_box(0), v_mvarId_3805_, v___f_3814_, v___y_3809_, v___y_3810_, v___y_3811_, v___y_3812_);
if (lean_obj_tag(v___x_3815_) == 0)
{
return v___x_3815_;
}
else
{
lean_object* v_a_3816_; lean_object* v___x_3818_; uint8_t v_isShared_3819_; uint8_t v_isSharedCheck_3823_; 
v_a_3816_ = lean_ctor_get(v___x_3815_, 0);
v_isSharedCheck_3823_ = !lean_is_exclusive(v___x_3815_);
if (v_isSharedCheck_3823_ == 0)
{
v___x_3818_ = v___x_3815_;
v_isShared_3819_ = v_isSharedCheck_3823_;
goto v_resetjp_3817_;
}
else
{
lean_inc(v_a_3816_);
lean_dec(v___x_3815_);
v___x_3818_ = lean_box(0);
v_isShared_3819_ = v_isSharedCheck_3823_;
goto v_resetjp_3817_;
}
v_resetjp_3817_:
{
lean_object* v___x_3821_; 
if (v_isShared_3819_ == 0)
{
v___x_3821_ = v___x_3818_;
goto v_reusejp_3820_;
}
else
{
lean_object* v_reuseFailAlloc_3822_; 
v_reuseFailAlloc_3822_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3822_, 0, v_a_3816_);
v___x_3821_ = v_reuseFailAlloc_3822_;
goto v_reusejp_3820_;
}
v_reusejp_3820_:
{
return v___x_3821_;
}
}
}
}
}
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg___boxed(lean_object* v_mvarId_3824_, lean_object* v_x_3825_, lean_object* v___y_3826_, lean_object* v___y_3827_, lean_object* v___y_3828_, lean_object* v___y_3829_, lean_object* v___y_3830_, lean_object* v___y_3831_, lean_object* v___y_3832_){
_start:
{
lean_object* v_res_3833_; 
v_res_3833_ = l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg(v_mvarId_3824_, v_x_3825_, v___y_3826_, v___y_3827_, v___y_3828_, v___y_3829_, v___y_3830_, v___y_3831_);
lean_dec(v___y_3831_);
lean_dec_ref(v___y_3830_);
lean_dec(v___y_3829_);
lean_dec_ref(v___y_3828_);
lean_dec(v___y_3827_);
lean_dec_ref(v___y_3826_);
return v_res_3833_;
}
}
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2(lean_object* v_00_u03b1_3834_, lean_object* v_mvarId_3835_, lean_object* v_x_3836_, lean_object* v___y_3837_, lean_object* v___y_3838_, lean_object* v___y_3839_, lean_object* v___y_3840_, lean_object* v___y_3841_, lean_object* v___y_3842_){
_start:
{
lean_object* v___x_3844_; 
v___x_3844_ = l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg(v_mvarId_3835_, v_x_3836_, v___y_3837_, v___y_3838_, v___y_3839_, v___y_3840_, v___y_3841_, v___y_3842_);
return v___x_3844_;
}
}
LEAN_EXPORT lean_object* l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___boxed(lean_object* v_00_u03b1_3845_, lean_object* v_mvarId_3846_, lean_object* v_x_3847_, lean_object* v___y_3848_, lean_object* v___y_3849_, lean_object* v___y_3850_, lean_object* v___y_3851_, lean_object* v___y_3852_, lean_object* v___y_3853_, lean_object* v___y_3854_){
_start:
{
lean_object* v_res_3855_; 
v_res_3855_ = l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2(v_00_u03b1_3845_, v_mvarId_3846_, v_x_3847_, v___y_3848_, v___y_3849_, v___y_3850_, v___y_3851_, v___y_3852_, v___y_3853_);
lean_dec(v___y_3853_);
lean_dec_ref(v___y_3852_);
lean_dec(v___y_3851_);
lean_dec_ref(v___y_3850_);
lean_dec(v___y_3849_);
lean_dec_ref(v___y_3848_);
return v_res_3855_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__1(size_t v_sz_3856_, size_t v_i_3857_, lean_object* v_bs_3858_, lean_object* v___y_3859_, lean_object* v___y_3860_, lean_object* v___y_3861_, lean_object* v___y_3862_, lean_object* v___y_3863_, lean_object* v___y_3864_, lean_object* v___y_3865_, lean_object* v___y_3866_){
_start:
{
uint8_t v___x_3868_; 
v___x_3868_ = lean_usize_dec_lt(v_i_3857_, v_sz_3856_);
if (v___x_3868_ == 0)
{
lean_object* v___x_3869_; 
v___x_3869_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3869_, 0, v_bs_3858_);
return v___x_3869_;
}
else
{
lean_object* v_v_3870_; lean_object* v___x_3871_; lean_object* v_bs_x27_3872_; lean_object* v___x_3873_; 
v_v_3870_ = lean_array_uget(v_bs_3858_, v_i_3857_);
v___x_3871_ = lean_unsigned_to_nat(0u);
v_bs_x27_3872_ = lean_array_uset(v_bs_3858_, v_i_3857_, v___x_3871_);
v___x_3873_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateQuantified(v_v_3870_, v___y_3859_, v___y_3860_, v___y_3861_, v___y_3862_, v___y_3863_, v___y_3864_, v___y_3865_, v___y_3866_);
if (lean_obj_tag(v___x_3873_) == 0)
{
lean_object* v_a_3874_; size_t v___x_3875_; size_t v___x_3876_; lean_object* v___x_3877_; 
v_a_3874_ = lean_ctor_get(v___x_3873_, 0);
lean_inc(v_a_3874_);
lean_dec_ref_known(v___x_3873_, 1);
v___x_3875_ = ((size_t)1ULL);
v___x_3876_ = lean_usize_add(v_i_3857_, v___x_3875_);
v___x_3877_ = lean_array_uset(v_bs_x27_3872_, v_i_3857_, v_a_3874_);
v_i_3857_ = v___x_3876_;
v_bs_3858_ = v___x_3877_;
goto _start;
}
else
{
lean_object* v_a_3879_; lean_object* v___x_3881_; uint8_t v_isShared_3882_; uint8_t v_isSharedCheck_3886_; 
lean_dec_ref(v_bs_x27_3872_);
v_a_3879_ = lean_ctor_get(v___x_3873_, 0);
v_isSharedCheck_3886_ = !lean_is_exclusive(v___x_3873_);
if (v_isSharedCheck_3886_ == 0)
{
v___x_3881_ = v___x_3873_;
v_isShared_3882_ = v_isSharedCheck_3886_;
goto v_resetjp_3880_;
}
else
{
lean_inc(v_a_3879_);
lean_dec(v___x_3873_);
v___x_3881_ = lean_box(0);
v_isShared_3882_ = v_isSharedCheck_3886_;
goto v_resetjp_3880_;
}
v_resetjp_3880_:
{
lean_object* v___x_3884_; 
if (v_isShared_3882_ == 0)
{
v___x_3884_ = v___x_3881_;
goto v_reusejp_3883_;
}
else
{
lean_object* v_reuseFailAlloc_3885_; 
v_reuseFailAlloc_3885_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3885_, 0, v_a_3879_);
v___x_3884_ = v_reuseFailAlloc_3885_;
goto v_reusejp_3883_;
}
v_reusejp_3883_:
{
return v___x_3884_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__1___boxed(lean_object* v_sz_3887_, lean_object* v_i_3888_, lean_object* v_bs_3889_, lean_object* v___y_3890_, lean_object* v___y_3891_, lean_object* v___y_3892_, lean_object* v___y_3893_, lean_object* v___y_3894_, lean_object* v___y_3895_, lean_object* v___y_3896_, lean_object* v___y_3897_, lean_object* v___y_3898_){
_start:
{
size_t v_sz_boxed_3899_; size_t v_i_boxed_3900_; lean_object* v_res_3901_; 
v_sz_boxed_3899_ = lean_unbox_usize(v_sz_3887_);
lean_dec(v_sz_3887_);
v_i_boxed_3900_ = lean_unbox_usize(v_i_3888_);
lean_dec(v_i_3888_);
v_res_3901_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__1(v_sz_boxed_3899_, v_i_boxed_3900_, v_bs_3889_, v___y_3890_, v___y_3891_, v___y_3892_, v___y_3893_, v___y_3894_, v___y_3895_, v___y_3896_, v___y_3897_);
lean_dec(v___y_3897_);
lean_dec_ref(v___y_3896_);
lean_dec(v___y_3895_);
lean_dec_ref(v___y_3894_);
lean_dec(v___y_3893_);
lean_dec_ref(v___y_3892_);
lean_dec(v___y_3891_);
lean_dec_ref(v___y_3890_);
return v_res_3901_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__0(size_t v_sz_3902_, size_t v_i_3903_, lean_object* v_bs_3904_, lean_object* v___y_3905_, lean_object* v___y_3906_, lean_object* v___y_3907_, lean_object* v___y_3908_, lean_object* v___y_3909_, lean_object* v___y_3910_, lean_object* v___y_3911_, lean_object* v___y_3912_){
_start:
{
uint8_t v___x_3914_; 
v___x_3914_ = lean_usize_dec_lt(v_i_3903_, v_sz_3902_);
if (v___x_3914_ == 0)
{
lean_object* v___x_3915_; 
v___x_3915_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3915_, 0, v_bs_3904_);
return v___x_3915_;
}
else
{
lean_object* v_v_3916_; lean_object* v___x_3917_; lean_object* v_bs_x27_3918_; lean_object* v___x_3919_; 
v_v_3916_ = lean_array_uget(v_bs_3904_, v_i_3903_);
v___x_3917_ = lean_unsigned_to_nat(0u);
v_bs_x27_3918_ = lean_array_uset(v_bs_3904_, v_i_3903_, v___x_3917_);
v___x_3919_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateGround(v_v_3916_, v___y_3905_, v___y_3906_, v___y_3907_, v___y_3908_, v___y_3909_, v___y_3910_, v___y_3911_, v___y_3912_);
if (lean_obj_tag(v___x_3919_) == 0)
{
lean_object* v_a_3920_; size_t v___x_3921_; size_t v___x_3922_; lean_object* v___x_3923_; 
v_a_3920_ = lean_ctor_get(v___x_3919_, 0);
lean_inc(v_a_3920_);
lean_dec_ref_known(v___x_3919_, 1);
v___x_3921_ = ((size_t)1ULL);
v___x_3922_ = lean_usize_add(v_i_3903_, v___x_3921_);
v___x_3923_ = lean_array_uset(v_bs_x27_3918_, v_i_3903_, v_a_3920_);
v_i_3903_ = v___x_3922_;
v_bs_3904_ = v___x_3923_;
goto _start;
}
else
{
lean_object* v_a_3925_; lean_object* v___x_3927_; uint8_t v_isShared_3928_; uint8_t v_isSharedCheck_3932_; 
lean_dec_ref(v_bs_x27_3918_);
v_a_3925_ = lean_ctor_get(v___x_3919_, 0);
v_isSharedCheck_3932_ = !lean_is_exclusive(v___x_3919_);
if (v_isSharedCheck_3932_ == 0)
{
v___x_3927_ = v___x_3919_;
v_isShared_3928_ = v_isSharedCheck_3932_;
goto v_resetjp_3926_;
}
else
{
lean_inc(v_a_3925_);
lean_dec(v___x_3919_);
v___x_3927_ = lean_box(0);
v_isShared_3928_ = v_isSharedCheck_3932_;
goto v_resetjp_3926_;
}
v_resetjp_3926_:
{
lean_object* v___x_3930_; 
if (v_isShared_3928_ == 0)
{
v___x_3930_ = v___x_3927_;
goto v_reusejp_3929_;
}
else
{
lean_object* v_reuseFailAlloc_3931_; 
v_reuseFailAlloc_3931_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3931_, 0, v_a_3925_);
v___x_3930_ = v_reuseFailAlloc_3931_;
goto v_reusejp_3929_;
}
v_reusejp_3929_:
{
return v___x_3930_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__0___boxed(lean_object* v_sz_3933_, lean_object* v_i_3934_, lean_object* v_bs_3935_, lean_object* v___y_3936_, lean_object* v___y_3937_, lean_object* v___y_3938_, lean_object* v___y_3939_, lean_object* v___y_3940_, lean_object* v___y_3941_, lean_object* v___y_3942_, lean_object* v___y_3943_, lean_object* v___y_3944_){
_start:
{
size_t v_sz_boxed_3945_; size_t v_i_boxed_3946_; lean_object* v_res_3947_; 
v_sz_boxed_3945_ = lean_unbox_usize(v_sz_3933_);
lean_dec(v_sz_3933_);
v_i_boxed_3946_ = lean_unbox_usize(v_i_3934_);
lean_dec(v_i_3934_);
v_res_3947_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__0(v_sz_boxed_3945_, v_i_boxed_3946_, v_bs_3935_, v___y_3936_, v___y_3937_, v___y_3938_, v___y_3939_, v___y_3940_, v___y_3941_, v___y_3942_, v___y_3943_);
lean_dec(v___y_3943_);
lean_dec_ref(v___y_3942_);
lean_dec(v___y_3941_);
lean_dec_ref(v___y_3940_);
lean_dec(v___y_3939_);
lean_dec_ref(v___y_3938_);
lean_dec(v___y_3937_);
lean_dec_ref(v___y_3936_);
return v_res_3947_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__0(size_t v_sz_3948_, size_t v___x_3949_, lean_object* v_groundFacts_3950_, lean_object* v_quantifiedFacts_3951_, lean_object* v_snd_3952_, lean_object* v_fst_3953_, lean_object* v_sortMap_3954_, lean_object* v_a_3955_, lean_object* v___y_3956_, lean_object* v___y_3957_, lean_object* v___y_3958_, lean_object* v___y_3959_, lean_object* v___y_3960_, lean_object* v___y_3961_, lean_object* v___y_3962_, lean_object* v___y_3963_){
_start:
{
lean_object* v___x_3965_; 
v___x_3965_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__0(v_sz_3948_, v___x_3949_, v_groundFacts_3950_, v___y_3956_, v___y_3957_, v___y_3958_, v___y_3959_, v___y_3960_, v___y_3961_, v___y_3962_, v___y_3963_);
if (lean_obj_tag(v___x_3965_) == 0)
{
lean_object* v_a_3966_; size_t v_sz_3967_; lean_object* v___x_3968_; 
v_a_3966_ = lean_ctor_get(v___x_3965_, 0);
lean_inc(v_a_3966_);
lean_dec_ref_known(v___x_3965_, 1);
v_sz_3967_ = lean_array_size(v_quantifiedFacts_3951_);
v___x_3968_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__1(v_sz_3967_, v___x_3949_, v_quantifiedFacts_3951_, v___y_3956_, v___y_3957_, v___y_3958_, v___y_3959_, v___y_3960_, v___y_3961_, v___y_3962_, v___y_3963_);
if (lean_obj_tag(v___x_3968_) == 0)
{
lean_object* v_a_3969_; lean_object* v___x_3971_; uint8_t v_isShared_3972_; uint8_t v_isSharedCheck_3978_; 
v_a_3969_ = lean_ctor_get(v___x_3968_, 0);
v_isSharedCheck_3978_ = !lean_is_exclusive(v___x_3968_);
if (v_isSharedCheck_3978_ == 0)
{
v___x_3971_ = v___x_3968_;
v_isShared_3972_ = v_isSharedCheck_3978_;
goto v_resetjp_3970_;
}
else
{
lean_inc(v_a_3969_);
lean_dec(v___x_3968_);
v___x_3971_ = lean_box(0);
v_isShared_3972_ = v_isSharedCheck_3978_;
goto v_resetjp_3970_;
}
v_resetjp_3970_:
{
lean_object* v___x_3973_; lean_object* v___x_3974_; lean_object* v___x_3976_; 
v___x_3973_ = l_Array_append___redArg(v_a_3966_, v_snd_3952_);
v___x_3974_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_3974_, 0, v_fst_3953_);
lean_ctor_set(v___x_3974_, 1, v_sortMap_3954_);
lean_ctor_set(v___x_3974_, 2, v_a_3955_);
lean_ctor_set(v___x_3974_, 3, v___x_3973_);
lean_ctor_set(v___x_3974_, 4, v_a_3969_);
if (v_isShared_3972_ == 0)
{
lean_ctor_set(v___x_3971_, 0, v___x_3974_);
v___x_3976_ = v___x_3971_;
goto v_reusejp_3975_;
}
else
{
lean_object* v_reuseFailAlloc_3977_; 
v_reuseFailAlloc_3977_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3977_, 0, v___x_3974_);
v___x_3976_ = v_reuseFailAlloc_3977_;
goto v_reusejp_3975_;
}
v_reusejp_3975_:
{
return v___x_3976_;
}
}
}
else
{
lean_object* v_a_3979_; lean_object* v___x_3981_; uint8_t v_isShared_3982_; uint8_t v_isSharedCheck_3986_; 
lean_dec(v_a_3966_);
lean_dec_ref(v_a_3955_);
lean_dec_ref(v_sortMap_3954_);
lean_dec_ref(v_fst_3953_);
v_a_3979_ = lean_ctor_get(v___x_3968_, 0);
v_isSharedCheck_3986_ = !lean_is_exclusive(v___x_3968_);
if (v_isSharedCheck_3986_ == 0)
{
v___x_3981_ = v___x_3968_;
v_isShared_3982_ = v_isSharedCheck_3986_;
goto v_resetjp_3980_;
}
else
{
lean_inc(v_a_3979_);
lean_dec(v___x_3968_);
v___x_3981_ = lean_box(0);
v_isShared_3982_ = v_isSharedCheck_3986_;
goto v_resetjp_3980_;
}
v_resetjp_3980_:
{
lean_object* v___x_3984_; 
if (v_isShared_3982_ == 0)
{
v___x_3984_ = v___x_3981_;
goto v_reusejp_3983_;
}
else
{
lean_object* v_reuseFailAlloc_3985_; 
v_reuseFailAlloc_3985_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3985_, 0, v_a_3979_);
v___x_3984_ = v_reuseFailAlloc_3985_;
goto v_reusejp_3983_;
}
v_reusejp_3983_:
{
return v___x_3984_;
}
}
}
}
else
{
lean_object* v_a_3987_; lean_object* v___x_3989_; uint8_t v_isShared_3990_; uint8_t v_isSharedCheck_3994_; 
lean_dec_ref(v_a_3955_);
lean_dec_ref(v_sortMap_3954_);
lean_dec_ref(v_fst_3953_);
lean_dec_ref(v_quantifiedFacts_3951_);
v_a_3987_ = lean_ctor_get(v___x_3965_, 0);
v_isSharedCheck_3994_ = !lean_is_exclusive(v___x_3965_);
if (v_isSharedCheck_3994_ == 0)
{
v___x_3989_ = v___x_3965_;
v_isShared_3990_ = v_isSharedCheck_3994_;
goto v_resetjp_3988_;
}
else
{
lean_inc(v_a_3987_);
lean_dec(v___x_3965_);
v___x_3989_ = lean_box(0);
v_isShared_3990_ = v_isSharedCheck_3994_;
goto v_resetjp_3988_;
}
v_resetjp_3988_:
{
lean_object* v___x_3992_; 
if (v_isShared_3990_ == 0)
{
v___x_3992_ = v___x_3989_;
goto v_reusejp_3991_;
}
else
{
lean_object* v_reuseFailAlloc_3993_; 
v_reuseFailAlloc_3993_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3993_, 0, v_a_3987_);
v___x_3992_ = v_reuseFailAlloc_3993_;
goto v_reusejp_3991_;
}
v_reusejp_3991_:
{
return v___x_3992_;
}
}
}
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__0___boxed(lean_object** _args){
lean_object* v_sz_3995_ = _args[0];
lean_object* v___x_3996_ = _args[1];
lean_object* v_groundFacts_3997_ = _args[2];
lean_object* v_quantifiedFacts_3998_ = _args[3];
lean_object* v_snd_3999_ = _args[4];
lean_object* v_fst_4000_ = _args[5];
lean_object* v_sortMap_4001_ = _args[6];
lean_object* v_a_4002_ = _args[7];
lean_object* v___y_4003_ = _args[8];
lean_object* v___y_4004_ = _args[9];
lean_object* v___y_4005_ = _args[10];
lean_object* v___y_4006_ = _args[11];
lean_object* v___y_4007_ = _args[12];
lean_object* v___y_4008_ = _args[13];
lean_object* v___y_4009_ = _args[14];
lean_object* v___y_4010_ = _args[15];
lean_object* v___y_4011_ = _args[16];
_start:
{
size_t v_sz_boxed_4012_; size_t v___x_3862__boxed_4013_; lean_object* v_res_4014_; 
v_sz_boxed_4012_ = lean_unbox_usize(v_sz_3995_);
lean_dec(v_sz_3995_);
v___x_3862__boxed_4013_ = lean_unbox_usize(v___x_3996_);
lean_dec(v___x_3996_);
v_res_4014_ = l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__0(v_sz_boxed_4012_, v___x_3862__boxed_4013_, v_groundFacts_3997_, v_quantifiedFacts_3998_, v_snd_3999_, v_fst_4000_, v_sortMap_4001_, v_a_4002_, v___y_4003_, v___y_4004_, v___y_4005_, v___y_4006_, v___y_4007_, v___y_4008_, v___y_4009_, v___y_4010_);
lean_dec(v___y_4010_);
lean_dec_ref(v___y_4009_);
lean_dec(v___y_4008_);
lean_dec_ref(v___y_4007_);
lean_dec(v___y_4006_);
lean_dec_ref(v___y_4005_);
lean_dec(v___y_4004_);
lean_dec_ref(v___y_4003_);
lean_dec_ref(v_snd_3999_);
return v_res_4014_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1(lean_object* v_sortInfo_4017_, uint8_t v_symBreak_4018_, lean_object* v_predInfo_4019_, lean_object* v_sortMap_4020_, lean_object* v_groundFacts_4021_, lean_object* v_quantifiedFacts_4022_, lean_object* v___y_4023_, lean_object* v___y_4024_, lean_object* v___y_4025_, lean_object* v___y_4026_, lean_object* v___y_4027_, lean_object* v___y_4028_){
_start:
{
lean_object* v___x_4030_; 
v___x_4030_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translateSorts(v_sortInfo_4017_, v_symBreak_4018_, v___y_4023_, v___y_4024_, v___y_4025_, v___y_4026_, v___y_4027_, v___y_4028_);
if (lean_obj_tag(v___x_4030_) == 0)
{
lean_object* v_a_4031_; lean_object* v_fst_4032_; lean_object* v_snd_4033_; lean_object* v___x_4034_; 
v_a_4031_ = lean_ctor_get(v___x_4030_, 0);
lean_inc(v_a_4031_);
lean_dec_ref_known(v___x_4030_, 1);
v_fst_4032_ = lean_ctor_get(v_a_4031_, 0);
lean_inc(v_fst_4032_);
v_snd_4033_ = lean_ctor_get(v_a_4031_, 1);
lean_inc(v_snd_4033_);
lean_dec(v_a_4031_);
v___x_4034_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds(v_predInfo_4019_, v_fst_4032_, v___y_4023_, v___y_4024_, v___y_4025_, v___y_4026_, v___y_4027_, v___y_4028_);
if (lean_obj_tag(v___x_4034_) == 0)
{
lean_object* v_a_4035_; lean_object* v___x_4036_; lean_object* v___x_4037_; size_t v_sz_4038_; lean_object* v___x_4039_; lean_object* v___x_4040_; lean_object* v___f_4041_; lean_object* v___x_4042_; 
v_a_4035_ = lean_ctor_get(v___x_4034_, 0);
lean_inc_n(v_a_4035_, 2);
lean_dec_ref_known(v___x_4034_, 1);
v___x_4036_ = lean_obj_once(&l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0, &l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0_once, _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_translatePreds___closed__0);
lean_inc_ref(v_sortMap_4020_);
lean_inc(v_fst_4032_);
v___x_4037_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_4037_, 0, v_a_4035_);
lean_ctor_set(v___x_4037_, 1, v_fst_4032_);
lean_ctor_set(v___x_4037_, 2, v_sortMap_4020_);
lean_ctor_set(v___x_4037_, 3, v___x_4036_);
v_sz_4038_ = lean_array_size(v_groundFacts_4021_);
v___x_4039_ = lean_box_usize(v_sz_4038_);
v___x_4040_ = ((lean_object*)(l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1___boxed__const__1));
v___f_4041_ = lean_alloc_closure((void*)(l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__0___boxed), 17, 8);
lean_closure_set(v___f_4041_, 0, v___x_4039_);
lean_closure_set(v___f_4041_, 1, v___x_4040_);
lean_closure_set(v___f_4041_, 2, v_groundFacts_4021_);
lean_closure_set(v___f_4041_, 3, v_quantifiedFacts_4022_);
lean_closure_set(v___f_4041_, 4, v_snd_4033_);
lean_closure_set(v___f_4041_, 5, v_fst_4032_);
lean_closure_set(v___f_4041_, 6, v_sortMap_4020_);
lean_closure_set(v___f_4041_, 7, v_a_4035_);
v___x_4042_ = l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_TranslateExprM_run___redArg(v___x_4037_, v___f_4041_, v___y_4023_, v___y_4024_, v___y_4025_, v___y_4026_, v___y_4027_, v___y_4028_);
return v___x_4042_;
}
else
{
lean_object* v_a_4043_; lean_object* v___x_4045_; uint8_t v_isShared_4046_; uint8_t v_isSharedCheck_4050_; 
lean_dec(v_snd_4033_);
lean_dec(v_fst_4032_);
lean_dec_ref(v_quantifiedFacts_4022_);
lean_dec_ref(v_groundFacts_4021_);
lean_dec_ref(v_sortMap_4020_);
v_a_4043_ = lean_ctor_get(v___x_4034_, 0);
v_isSharedCheck_4050_ = !lean_is_exclusive(v___x_4034_);
if (v_isSharedCheck_4050_ == 0)
{
v___x_4045_ = v___x_4034_;
v_isShared_4046_ = v_isSharedCheck_4050_;
goto v_resetjp_4044_;
}
else
{
lean_inc(v_a_4043_);
lean_dec(v___x_4034_);
v___x_4045_ = lean_box(0);
v_isShared_4046_ = v_isSharedCheck_4050_;
goto v_resetjp_4044_;
}
v_resetjp_4044_:
{
lean_object* v___x_4048_; 
if (v_isShared_4046_ == 0)
{
v___x_4048_ = v___x_4045_;
goto v_reusejp_4047_;
}
else
{
lean_object* v_reuseFailAlloc_4049_; 
v_reuseFailAlloc_4049_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4049_, 0, v_a_4043_);
v___x_4048_ = v_reuseFailAlloc_4049_;
goto v_reusejp_4047_;
}
v_reusejp_4047_:
{
return v___x_4048_;
}
}
}
}
else
{
lean_object* v_a_4051_; lean_object* v___x_4053_; uint8_t v_isShared_4054_; uint8_t v_isSharedCheck_4058_; 
lean_dec_ref(v_quantifiedFacts_4022_);
lean_dec_ref(v_groundFacts_4021_);
lean_dec_ref(v_sortMap_4020_);
v_a_4051_ = lean_ctor_get(v___x_4030_, 0);
v_isSharedCheck_4058_ = !lean_is_exclusive(v___x_4030_);
if (v_isSharedCheck_4058_ == 0)
{
v___x_4053_ = v___x_4030_;
v_isShared_4054_ = v_isSharedCheck_4058_;
goto v_resetjp_4052_;
}
else
{
lean_inc(v_a_4051_);
lean_dec(v___x_4030_);
v___x_4053_ = lean_box(0);
v_isShared_4054_ = v_isSharedCheck_4058_;
goto v_resetjp_4052_;
}
v_resetjp_4052_:
{
lean_object* v___x_4056_; 
if (v_isShared_4054_ == 0)
{
v___x_4056_ = v___x_4053_;
goto v_reusejp_4055_;
}
else
{
lean_object* v_reuseFailAlloc_4057_; 
v_reuseFailAlloc_4057_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4057_, 0, v_a_4051_);
v___x_4056_ = v_reuseFailAlloc_4057_;
goto v_reusejp_4055_;
}
v_reusejp_4055_:
{
return v___x_4056_;
}
}
}
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1___boxed(lean_object* v_sortInfo_4059_, lean_object* v_symBreak_4060_, lean_object* v_predInfo_4061_, lean_object* v_sortMap_4062_, lean_object* v_groundFacts_4063_, lean_object* v_quantifiedFacts_4064_, lean_object* v___y_4065_, lean_object* v___y_4066_, lean_object* v___y_4067_, lean_object* v___y_4068_, lean_object* v___y_4069_, lean_object* v___y_4070_, lean_object* v___y_4071_){
_start:
{
uint8_t v_symBreak_boxed_4072_; lean_object* v_res_4073_; 
v_symBreak_boxed_4072_ = lean_unbox(v_symBreak_4060_);
v_res_4073_ = l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1(v_sortInfo_4059_, v_symBreak_boxed_4072_, v_predInfo_4061_, v_sortMap_4062_, v_groundFacts_4063_, v_quantifiedFacts_4064_, v___y_4065_, v___y_4066_, v___y_4067_, v___y_4068_, v___y_4069_, v___y_4070_);
lean_dec(v___y_4070_);
lean_dec_ref(v___y_4069_);
lean_dec(v___y_4068_);
lean_dec_ref(v___y_4067_);
lean_dec(v___y_4066_);
lean_dec_ref(v___y_4065_);
lean_dec_ref(v_predInfo_4061_);
return v_res_4073_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec(lean_object* v_problem_4074_, lean_object* v_g_4075_, uint8_t v_symBreak_4076_, lean_object* v_a_4077_, lean_object* v_a_4078_, lean_object* v_a_4079_, lean_object* v_a_4080_, lean_object* v_a_4081_, lean_object* v_a_4082_){
_start:
{
lean_object* v_sortInfo_4084_; lean_object* v_sortMap_4085_; lean_object* v_predInfo_4086_; lean_object* v_groundFacts_4087_; lean_object* v_quantifiedFacts_4088_; lean_object* v___x_4089_; lean_object* v___f_4090_; lean_object* v___x_4091_; 
v_sortInfo_4084_ = lean_ctor_get(v_problem_4074_, 0);
lean_inc_ref(v_sortInfo_4084_);
v_sortMap_4085_ = lean_ctor_get(v_problem_4074_, 1);
lean_inc_ref(v_sortMap_4085_);
v_predInfo_4086_ = lean_ctor_get(v_problem_4074_, 2);
lean_inc_ref(v_predInfo_4086_);
v_groundFacts_4087_ = lean_ctor_get(v_problem_4074_, 3);
lean_inc_ref(v_groundFacts_4087_);
v_quantifiedFacts_4088_ = lean_ctor_get(v_problem_4074_, 4);
lean_inc_ref(v_quantifiedFacts_4088_);
lean_dec_ref(v_problem_4074_);
v___x_4089_ = lean_box(v_symBreak_4076_);
v___f_4090_ = lean_alloc_closure((void*)(l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___lam__1___boxed), 13, 6);
lean_closure_set(v___f_4090_, 0, v_sortInfo_4084_);
lean_closure_set(v___f_4090_, 1, v___x_4089_);
lean_closure_set(v___f_4090_, 2, v_predInfo_4086_);
lean_closure_set(v___f_4090_, 3, v_sortMap_4085_);
lean_closure_set(v___f_4090_, 4, v_groundFacts_4087_);
lean_closure_set(v___f_4090_, 5, v_quantifiedFacts_4088_);
v___x_4091_ = l_Lean_MVarId_withContext___at___00Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec_spec__2___redArg(v_g_4075_, v___f_4090_, v_a_4077_, v_a_4078_, v_a_4079_, v_a_4080_, v_a_4081_, v_a_4082_);
return v___x_4091_;
}
}
LEAN_EXPORT lean_object* l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec___boxed(lean_object* v_problem_4092_, lean_object* v_g_4093_, lean_object* v_symBreak_4094_, lean_object* v_a_4095_, lean_object* v_a_4096_, lean_object* v_a_4097_, lean_object* v_a_4098_, lean_object* v_a_4099_, lean_object* v_a_4100_, lean_object* v_a_4101_){
_start:
{
uint8_t v_symBreak_boxed_4102_; lean_object* v_res_4103_; 
v_symBreak_boxed_4102_ = lean_unbox(v_symBreak_4094_);
v_res_4103_ = l_Lean_Meta_Tactic_BVDecide_EPR_epr2BitVec(v_problem_4092_, v_g_4093_, v_symBreak_boxed_4102_, v_a_4095_, v_a_4096_, v_a_4097_, v_a_4098_, v_a_4099_, v_a_4100_);
lean_dec(v_a_4100_);
lean_dec_ref(v_a_4099_);
lean_dec(v_a_4098_);
lean_dec_ref(v_a_4097_);
lean_dec(v_a_4096_);
lean_dec_ref(v_a_4095_);
return v_res_4103_;
}
}
lean_object* runtime_initialize_Lean_Meta_Tactic_BVDecide_EPR_Basic(uint8_t builtin);
lean_object* runtime_initialize_Std_Tactic_BVDecide_Syntax(uint8_t builtin);
lean_object* runtime_initialize_Std_Tactic_BVDecide_EPR_BitVec(uint8_t builtin);
lean_object* runtime_initialize_Std_Tactic_BVDecide_Normalize_Prop(uint8_t builtin);
lean_object* runtime_initialize_Lean_Meta_Sym_Simp_Rewrite(uint8_t builtin);
lean_object* runtime_initialize_Lean_Meta_Sym_AbstractS(uint8_t builtin);
lean_object* runtime_initialize_Lean_Meta_AppBuilder(uint8_t builtin);
lean_object* runtime_initialize_Init_Data_Range_Polymorphic_Iterators(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_runtime_initialized = false;
LEAN_EXPORT lean_object* runtime_initialize_Lean_Meta_Tactic_BVDecide_EPR_BitVec(uint8_t builtin) {
lean_object * res;
if (_G_runtime_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_runtime_initialized = true;
lean_initialize_runtime_module();
res = runtime_initialize_Lean_Meta_Tactic_BVDecide_EPR_Basic(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Std_Tactic_BVDecide_Syntax(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Std_Tactic_BVDecide_EPR_BitVec(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Std_Tactic_BVDecide_Normalize_Prop(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Lean_Meta_Sym_Simp_Rewrite(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Lean_Meta_Sym_AbstractS(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Lean_Meta_AppBuilder(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Init_Data_Range_Polymorphic_Iterators(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default = _init_l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default();
lean_mark_persistent(l_Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo_default);
l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo = _init_l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo();
lean_mark_persistent(l___private_Lean_Meta_Tactic_BVDecide_EPR_BitVec_0__Lean_Meta_Tactic_BVDecide_EPR_instInhabitedVarInfo);
return lean_io_result_mk_ok(lean_box(0));
}
static bool _G_meta_initialized = false;
LEAN_EXPORT lean_object* meta_initialize_Lean_Meta_Tactic_BVDecide_EPR_BitVec(uint8_t builtin) {
lean_object * res;
if (_G_meta_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_meta_initialized = true;
return lean_io_result_mk_ok(lean_box(0));
}
lean_object* initialize_Lean_Meta_Tactic_BVDecide_EPR_Basic(uint8_t builtin);
lean_object* initialize_Std_Tactic_BVDecide_Syntax(uint8_t builtin);
lean_object* initialize_Std_Tactic_BVDecide_EPR_BitVec(uint8_t builtin);
lean_object* initialize_Std_Tactic_BVDecide_Normalize_Prop(uint8_t builtin);
lean_object* initialize_Lean_Meta_Sym_Simp_Rewrite(uint8_t builtin);
lean_object* initialize_Lean_Meta_Sym_AbstractS(uint8_t builtin);
lean_object* initialize_Lean_Meta_AppBuilder(uint8_t builtin);
lean_object* initialize_Init_Data_Range_Polymorphic_Iterators(uint8_t builtin);
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_Lean_Meta_Tactic_BVDecide_EPR_BitVec(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
res = initialize_Lean_Meta_Tactic_BVDecide_EPR_Basic(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Std_Tactic_BVDecide_Syntax(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Std_Tactic_BVDecide_EPR_BitVec(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Std_Tactic_BVDecide_Normalize_Prop(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Meta_Sym_Simp_Rewrite(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Meta_Sym_AbstractS(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Meta_AppBuilder(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init_Data_Range_Polymorphic_Iterators(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = runtime_initialize_Lean_Meta_Tactic_BVDecide_EPR_BitVec(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = meta_initialize_Lean_Meta_Tactic_BVDecide_EPR_BitVec(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return initialize_Lean_Meta_Tactic_BVDecide_EPR_BitVec(builtin);
}
#ifdef __cplusplus
}
#endif
