#ifndef SCHEDULE_BUILDER_H
#define SCHEDULE_BUILDER_H

#include "cpm_engine.h"
#include "scheduler_types.h"
#include <map>
#include <sstream>
#include <string>

namespace construction_scheduler {

class ScheduleBuilder {
  public:
    explicit ScheduleBuilder(const ScheduleParameters &params) : params_(params) {}

    // Set duration overrides from config
    void setDurationOverrides(const std::map<std::string, int> &overrides) {
        durationOverrides_ = overrides;
    }

    CpmEngine buildSchedule() {
        CpmEngine cpm;

        // Phase 0: Administrative setup
        addPhase0(cpm);

        // Phase 1: Site preparation
        addPhase1(cpm);

        // Phase 2: Foundation
        addPhase2(cpm);

        // Phase 3: Superstructure (parameterized)
        std::string pred = "2.5.M";
        for (int level = 1; level <= params_.numFloors; ++level) {
            pred = addFloorCycle(cpm, level, pred);
        }

        // Phase 4: Building envelope
        for (int level = 1; level <= params_.numFloors; ++level) {
            const std::string structuralGate = "3.L" + std::to_string(level) + ".M";
            addEnvelopeExternalWalls(cpm, level, structuralGate);
            addWindowsAndOpenings(cpm, level);
        }

        return cpm;
    }

  private:
    ScheduleParameters params_;
    std::map<std::string, int> durationOverrides_;

    // Apply duration override if present, otherwise use default
    int getDuration(const std::string &taskId, int defaultDuration) const {
        auto it = durationOverrides_.find(taskId);
        if (it != durationOverrides_.end()) {
            return it->second;
        }
        return defaultDuration;
    }

    void addPhase0(CpmEngine &cpm) {
        cpm.addTask(Task{"0.1.1", "Contract award", getDuration("0.1.1", 2), {}});
        cpm.addTask(Task{"0.1.2", "Insurance and bonds", getDuration("0.1.2", 3), {"0.1.1"}});
        cpm.addTask(Task{"0.1.3", "Authority notifications", getDuration("0.1.3", 1), {"0.1.1"}});

        cpm.addTask(Task{"0.2.1", "Approved IFC drawings", getDuration("0.2.1", 4), {"0.1.1"}});
        cpm.addTask(
            Task{"0.2.2", "Method statements approval", getDuration("0.2.2", 2), {"0.1.1"}});
        cpm.addTask(
            Task{"0.2.3", "Construction program approval", getDuration("0.2.3", 2), {"0.1.1"}});
        cpm.addTask(Task{"0.2.M", "Phase 0.2 Complete", 0, {"0.2.1", "0.2.2", "0.2.3"}});

        cpm.addTask(Task{"0.3.1", "Site possession", getDuration("0.3.1", 1), {"0.2.3"}});
        cpm.addTask(Task{"0.3.2", "Temporary utilities setup", getDuration("0.3.2", 2), {"0.2.3"}});
        cpm.addTask(Task{"0.3.3", "Site offices installation", getDuration("0.3.3", 2), {"0.2.3"}});
        cpm.addTask(Task{"0.3.M", "Phase 0.3 Complete", 0, {"0.3.1", "0.3.2", "0.3.3"}});
    }

    void addPhase1(CpmEngine &cpm) {
        cpm.addTask(Task{"1.1.1", "Hoarding and fencing", getDuration("1.1.1", 2), {"0.3.3"}});
        cpm.addTask(Task{"1.1.2", "Access roads", getDuration("1.1.2", 3), {"0.3.3"}});
        cpm.addTask(Task{"1.1.3", "Material storage zones", getDuration("1.1.3", 1), {"0.3.3"}});
        cpm.addTask(Task{"1.1.M", "Phase 1.1 Complete", 0, {"1.1.1", "1.1.2", "1.1.3"}});

        cpm.addTask(Task{"1.2.1", "Safety induction", getDuration("1.2.1", 1), {"1.1.1"}});
        cpm.addTask(Task{"1.2.2", "Emergency arrangements", getDuration("1.2.2", 1), {"1.1.1"}});
        cpm.addTask(Task{"1.2.3", "HSE plan implementation", getDuration("1.2.3", 2), {"1.1.1"}});
        cpm.addTask(Task{"1.2.M", "Phase 1.2 Complete", 0, {"1.2.1", "1.2.2", "1.2.3"}});

        cpm.addTask(Task{"1.M", "Phase 1 Complete (Gate)", 0, {"1.1.M", "1.2.M"}});
    }

    void addPhase2(CpmEngine &cpm) {
        cpm.addTask(Task{"2.1.1", "Survey benchmarks", getDuration("2.1.1", 1), {"1.M"}});
        cpm.addTask(Task{"2.1.2", "Gridline marking", getDuration("2.1.2", 1), {"2.1.1"}});

        cpm.addTask(Task{"2.2.1", "Bulk excavation", getDuration("2.2.1", 3), {"2.1.2"}});
        cpm.addTask(Task{"2.2.2", "Trench excavation", getDuration("2.2.2", 2), {"2.2.1"}});
        cpm.addTask(Task{"2.2.M", "Phase 2.2 Complete", 0, {"2.2.2"}});

        cpm.addTask(Task{"2.3.1", "Blinding concrete", getDuration("2.3.1", 1), {"2.2.M"}});
        cpm.addTask(Task{"2.3.2", "Reinforcement fixing", getDuration("2.3.2", 2), {"2.3.1"}});
        cpm.addTask(Task{"2.3.3", "Formwork installation", getDuration("2.3.3", 2), {"2.3.2"}});
        cpm.addTask(Task{"2.3.4", "Concrete casting", getDuration("2.3.4", 1), {"2.3.3"}});
        cpm.addTask(Task{"2.3.M", "Phase 2.3 Complete", 0, {"2.3.4"}});

        cpm.addTask(Task{"2.4.1", "Engineer inspection", getDuration("2.4.1", 1), {"2.3.M"}});
        cpm.addTask(Task{"2.4.2", "Concrete curing period", getDuration("2.4.2", 7), {"2.4.1"}});
        cpm.addTask(Task{"2.4.M", "Foundation cured (Gate)", 0, {"2.4.2"}});

        cpm.addTask(Task{"2.5.1", "Approved backfill", getDuration("2.5.1", 2), {"2.4.2"}});
        cpm.addTask(Task{"2.5.2", "Compaction testing", getDuration("2.5.2", 1), {"2.5.1"}});
        cpm.addTask(Task{"2.5.M", "Phase 2.5 Complete", 0, {"2.5.2"}});
    }

    std::string addFloorCycle(CpmEngine &cpm, int level, const std::string &pred) {
        const auto &d = params_.floorDurations;

        // Vertical
        const std::string t311 = makeId("3.1.1", level);
        const std::string t312 = makeId("3.1.2", level);
        const std::string t313 = makeId("3.1.3", level);

        cpm.addTask(Task{t311,
                         "Column reinforcement (L" + std::to_string(level) + ")",
                         getDuration(t311, d.colReinf),
                         {pred}});
        cpm.addTask(Task{t312,
                         "Column formwork (L" + std::to_string(level) + ")",
                         getDuration(t312, d.colForm),
                         {t311}});
        cpm.addTask(Task{t313,
                         "Column casting (L" + std::to_string(level) + ")",
                         getDuration(t313, d.colCast),
                         {t312}});

        // Horizontal
        const std::string t321 = makeId("3.2.1", level);
        const std::string t322 = makeId("3.2.2", level);
        const std::string t323 = makeId("3.2.3", level);
        const std::string t324 = makeId("3.2.4", level);

        cpm.addTask(Task{t321,
                         "Beam reinforcement (L" + std::to_string(level) + ")",
                         getDuration(t321, d.beamReinf),
                         {t313}});
        cpm.addTask(Task{t322,
                         "Slab reinforcement (L" + std::to_string(level) + ")",
                         getDuration(t322, d.slabReinf),
                         {t321}});
        cpm.addTask(Task{t323,
                         "Slab formwork (L" + std::to_string(level) + ")",
                         getDuration(t323, d.slabForm),
                         {t322}});
        cpm.addTask(Task{t324,
                         "Slab casting (L" + std::to_string(level) + ")",
                         getDuration(t324, d.slabCast),
                         {t323}});

        // Curing
        const std::string t331 = makeId("3.3.1", level);
        const std::string t332 = makeId("3.3.2", level);

        cpm.addTask(Task{t331,
                         "Initial curing (L" + std::to_string(level) + ")",
                         getDuration(t331, d.initCure),
                         {t324}});
        cpm.addTask(Task{t332,
                         "Formwork striking (L" + std::to_string(level) + ")",
                         getDuration(t332, d.striking),
                         {t331}});

        const std::string gate = makeGateId(level);
        cpm.addTask(Task{gate, "Level " + std::to_string(level) + " Complete (Gate)", 0, {t332}});

        return gate;
    }

    void addEnvelopeExternalWalls(CpmEngine &cpm, int level, const std::string &gate) {
        const std::string w411 = "4.1.1.L" + std::to_string(level);
        const std::string w412 = "4.1.2.L" + std::to_string(level);
        const std::string m41 = "4.1.M.L" + std::to_string(level);

        cpm.addTask(Task{w411,
                         "Masonry/cladding (L" + std::to_string(level) + ")",
                         getDuration(w411, 4),
                         {gate}});
        cpm.addTask(Task{w412,
                         "Anchorage checks (L" + std::to_string(level) + ")",
                         getDuration(w412, 1),
                         {w411}});
        cpm.addTask(Task{m41, "Phase 4.1 Complete (L" + std::to_string(level) + ")", 0, {w412}});
    }

    void addWindowsAndOpenings(CpmEngine &cpm, int level) {
        const std::string pred = "4.1.1.L" + std::to_string(level);
        const std::string w421 = "4.2.1.L" + std::to_string(level);
        const std::string w422 = "4.2.2.L" + std::to_string(level);
        const std::string m42 = "4.2.M.L" + std::to_string(level);

        cpm.addTask(Task{w421,
                         "Frame installation (L" + std::to_string(level) + ")",
                         getDuration(w421, 2),
                         {pred}});
        cpm.addTask(
            Task{w422, "Glazing (L" + std::to_string(level) + ")", getDuration(w422, 2), {w421}});
        cpm.addTask(Task{m42, "Phase 4.2 Complete (L" + std::to_string(level) + ")", 0, {w422}});
    }

    static std::string makeId(const std::string &base, int level) {
        std::ostringstream oss;
        oss << base << ".L" << level;
        return oss.str();
    }

    static std::string makeGateId(int level) {
        std::ostringstream oss;
        oss << "3.L" << level << ".M";
        return oss.str();
    }
};

} // namespace construction_scheduler

#endif // SCHEDULE_BUILDER_H
