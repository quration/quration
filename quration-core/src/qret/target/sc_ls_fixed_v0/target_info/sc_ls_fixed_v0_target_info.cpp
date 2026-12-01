/**
 * @file qret/target/sc_ls_fixed_v0/target_info/sc_ls_fixed_v0_target_info.cpp
 * @brief SC_LS_FIXED_V0 target implementation.
 */

#include "qret/target/sc_ls_fixed_v0/target_info/sc_ls_fixed_v0_target_info.h"

#include <iostream>
#include <memory>
#include <string>

#include "qret/target/sc_ls_fixed_v0/calc_compile_info.h"
#include "qret/target/sc_ls_fixed_v0/pipeline_state.h"
#include "qret/target/sc_ls_fixed_v0/sc_ls_fixed_v0_compile_backend.h"
#include "qret/target/sc_ls_fixed_v0/sc_ls_fixed_v0_target_machine.h"
#include "qret/target/target_enum.h"
#include "qret/target/target_registry.h"

namespace qret::sc_ls_fixed_v0 {
Target* GetSC_LS_FIXED_V0Target() {
    static Target ScLsFixedV0TargetObj;
    return &ScLsFixedV0TargetObj;
}
namespace {
ScLsFixedV0CompileBackend& GetScLsFixedV0CompileBackend() {
    static auto backend = ScLsFixedV0CompileBackend();
    return backend;
}
std::unique_ptr<CompileInfo> ProfilePipelineState(const std::string& input) {
    auto state = LoadPipelineState(input);
    if (!state.parameter.target.has_value()) {
        std::cerr << "SC_LS_FIXED_V0 pipeline state must contain parameter.target" << std::endl;
        return nullptr;
    }
    auto target_machine = ScLsFixedV0TargetMachine(*state.parameter.target);
    auto mf = MachineFunction(&target_machine);
    ApplyPipelineState(state, mf);
    // Compute the compile info afresh: CompileInfoWithTopology adds its rates to the state's.
    mf.InitializeCompileInfo(std::unique_ptr<CompileInfo>{});
    CompileInfoWithoutTopology().RunOnMachineFunction(mf);
    CompileInfoWithTopology().RunOnMachineFunction(mf);
    CompileInfoWithQecResourceEstimation().RunOnMachineFunction(mf);
    if (!mf.HasCompileInfo()) {
        std::cerr << "Failed to compute compile info." << std::endl;
        return nullptr;
    }
    return std::make_unique<ScLsFixedV0CompileInfo>(
            *static_cast<const ScLsFixedV0CompileInfo*>(mf.GetCompileInfo())
    );
}
bool PrintPipelineState(const std::string& input, AsmPrinter& printer) {
    auto state = LoadPipelineState(input);
    if (!state.parameter.target.has_value()) {
        std::cerr << "SC_LS_FIXED_V0 pipeline state must contain parameter.target" << std::endl;
        return false;
    }
    auto target_machine = ScLsFixedV0TargetMachine(*state.parameter.target);
    auto mf = MachineFunction(&target_machine);
    ApplyPipelineState(state, mf);
    printer.RunOnMachineFunction(mf);
    return true;
}

const auto kScLsFixedV0Registered = []() {
    auto* registry = TargetRegistry::GetTargetRegistry();
    registry->RegisterTarget(
            GetSC_LS_FIXED_V0Target(),
            TargetEnum::SCLSFixedV0().ToString(),
            "SC_LS_FIXED_V0 target"
    );
    registry->RegisterCompileBackend(&GetScLsFixedV0CompileBackend());
    registry->RegisterProfiler(GetSC_LS_FIXED_V0Target(), ProfilePipelineState);
    registry->RegisterAsmSource(GetSC_LS_FIXED_V0Target(), PrintPipelineState);
    return true;
}();
}  // namespace
}  // namespace qret::sc_ls_fixed_v0
