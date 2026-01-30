#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Task {
    std::string id;
    std::string name;
    int duration;                   // time units (e.g., days)
    std::vector<std::string> preds; // predecessor IDs

    // CPM outputs
    int ES = 0, EF = 0, LS = 0, LF = 0, TF = 0;
};

static constexpr int INF = std::numeric_limits<int>::max();

struct CpmResult {
    std::vector<std::string> topoOrder;
    int projectDuration = 0;
};

class SchedulerCPM {
  public:
    void addTask(const Task &t) {
        if (tasks_.count(t.id)) {
            throw std::runtime_error("Duplicate task id: " + t.id);
        }
        tasks_[t.id] = t;
    }

    CpmResult compute() {
        auto order = topoSortOrThrow();
        forwardPass(order);
        int makespan = computeProjectDuration(order);
        backwardPass(order, makespan);
        computeTotalFloat(order);

        CpmResult res;
        res.topoOrder = order;
        res.projectDuration = makespan;
        return res;
    }

    const Task &task(const std::string &id) const { return tasks_.at(id); }

  private:
    std::unordered_map<std::string, Task> tasks_;

    std::vector<std::string> topoSortOrThrow() const {
        std::unordered_map<std::string, std::vector<std::string>> succs;
        std::unordered_map<std::string, int> indeg;

        for (const auto &[id, t] : tasks_) {
            indeg[id] = 0;
            succs[id] = {};
        }

        for (const auto &[id, t] : tasks_) {
            for (const auto &p : t.preds) {
                if (!tasks_.count(p)) {
                    throw std::runtime_error("Task " + id + " has unknown predecessor: " + p);
                }
                succs[p].push_back(id);
                indeg[id] += 1;
            }
        }

        std::queue<std::string> q;
        for (const auto &[id, deg] : indeg) {
            if (deg == 0)
                q.push(id);
        }

        std::vector<std::string> order;
        order.reserve(tasks_.size());

        while (!q.empty()) {
            auto u = q.front();
            q.pop();
            order.push_back(u);

            for (const auto &v : succs[u]) {
                indeg[v]--;
                if (indeg[v] == 0)
                    q.push(v);
            }
        }

        if (order.size() != tasks_.size()) {
            throw std::runtime_error("Cycle detected in dependency graph (topo sort incomplete).");
        }
        return order;
    }

    void forwardPass(const std::vector<std::string> &order) {
        for (const auto &id : order) {
            auto &t = tasks_.at(id);
            int es = 0;
            for (const auto &p : t.preds) {
                es = std::max(es, tasks_.at(p).EF);
            }
            t.ES = es;
            t.EF = t.ES + t.duration;
        }
    }

    int computeProjectDuration(const std::vector<std::string> &order) const {
        int makespan = 0;
        for (const auto &id : order) {
            makespan = std::max(makespan, tasks_.at(id).EF);
        }
        return makespan;
    }

    void backwardPass(const std::vector<std::string> &order, int makespan) {
        std::unordered_map<std::string, std::vector<std::string>> succs;
        for (const auto &[id, t] : tasks_)
            succs[id] = {};
        for (const auto &[id, t] : tasks_) {
            for (const auto &p : t.preds)
                succs[p].push_back(id);
        }

        for (auto &[id, t] : tasks_) {
            t.LF = makespan;
            t.LS = makespan - t.duration;
        }

        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            auto &t = tasks_.at(*it);
            if (!succs[t.id].empty()) {
                int lf = INF;
                for (const auto &s : succs[t.id]) {
                    lf = std::min(lf, tasks_.at(s).LS);
                }
                t.LF = lf;
                t.LS = t.LF - t.duration;
            }
        }
    }

    void computeTotalFloat(const std::vector<std::string> &order) {
        for (const auto &id : order) {
            auto &t = tasks_.at(id);
            t.TF = t.LS - t.ES;
        }
    }
};

static void printResults(const SchedulerCPM &cpm, const std::vector<std::string> &order,
                         int makespan) {
    std::cout << "Topological Execution Order:\n";
    for (size_t i = 0; i < order.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << order[i] << " - " << cpm.task(order[i]).name
                  << "\n";
    }
    std::cout << "\nProject Duration: " << makespan << " time units\n\n";

    std::cout << std::left << std::setw(14) << "ID" << std::setw(38) << "Name" << std::setw(6)
              << "Dur" << std::setw(6) << "ES" << std::setw(6) << "EF" << std::setw(6) << "LS"
              << std::setw(6) << "LF" << std::setw(6) << "TF" << "Critical\n";

    for (const auto &id : order) {
        const auto &t = cpm.task(id);
        bool critical = (t.TF == 0);
        std::cout << std::left << std::setw(14) << t.id << std::setw(38) << t.name << std::setw(6)
                  << t.duration << std::setw(6) << t.ES << std::setw(6) << t.EF << std::setw(6)
                  << t.LS << std::setw(6) << t.LF << std::setw(6) << t.TF
                  << (critical ? "YES" : "NO") << "\n";
    }
}

// ------------------------------------------------------------------
// OPTION B: Parameterized Superstructure Generator
// ------------------------------------------------------------------
struct FloorDurations {
    // 3.1 Vertical (per level)
    int colReinf = 2;
    int colForm = 2;
    int colCast = 1;

    // 3.2 Horizontal (per level)
    int beamReinf = 2;
    int slabReinf = 2;
    int slabForm = 2;
    int slabCast = 1;

    // 3.3 Curing & striking (per level)
    int initCure = 3;
    int striking = 1;
};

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

// Returns the gate id for this level: "3.L{level}.M"
static std::string addFloorCycle(SchedulerCPM &cpm, int level, const std::string &levelStartPred,
                                 const FloorDurations &d) {
    // 3.1 Vertical
    const std::string t311 = makeId("3.1.1", level);
    const std::string t312 = makeId("3.1.2", level);
    const std::string t313 = makeId("3.1.3", level);

    cpm.addTask(Task{t311,
                     "Column reinforcement (L" + std::to_string(level) + ")",
                     d.colReinf,
                     {levelStartPred}});
    cpm.addTask(Task{t312, "Column formwork (L" + std::to_string(level) + ")", d.colForm, {t311}});
    cpm.addTask(Task{t313, "Column casting (L" + std::to_string(level) + ")", d.colCast, {t312}});

    // 3.2 Horizontal (predecessor: same level 3.1.3)
    const std::string t321 = makeId("3.2.1", level);
    const std::string t322 = makeId("3.2.2", level);
    const std::string t323 = makeId("3.2.3", level);
    const std::string t324 = makeId("3.2.4", level);

    cpm.addTask(
        Task{t321, "Beam reinforcement (L" + std::to_string(level) + ")", d.beamReinf, {t313}});
    cpm.addTask(
        Task{t322, "Slab reinforcement (L" + std::to_string(level) + ")", d.slabReinf, {t321}});
    cpm.addTask(Task{t323, "Slab formwork (L" + std::to_string(level) + ")", d.slabForm, {t322}});
    cpm.addTask(Task{t324, "Slab casting (L" + std::to_string(level) + ")", d.slabCast, {t323}});

    // 3.3 Curing & strength gain (mandatory predecessor to next level)
    const std::string t331 = makeId("3.3.1", level);
    const std::string t332 = makeId("3.3.2", level);

    cpm.addTask(Task{t331, "Initial curing (L" + std::to_string(level) + ")", d.initCure, {t324}});
    cpm.addTask(
        Task{t332, "Formwork striking (L" + std::to_string(level) + ")", d.striking, {t331}});

    // Level gate: next level depends on this
    const std::string gate = makeGateId(level);
    cpm.addTask(Task{gate, "Level " + std::to_string(level) + " Complete (Gate)", 0, {t332}});

    return gate;
}

// ------------------------------------------------------------------
// PHASE 4.1 — Building Envelope: External Walls (per level)
// ------------------------------------------------------------------
static void addEnvelopeExternalWalls(SchedulerCPM &cpm, int level,
                                     const std::string &structuralStabilityGate // 3.L{L}.M
) {
    const std::string w411 = "4.1.1.L" + std::to_string(level);
    const std::string w412 = "4.1.2.L" + std::to_string(level);
    const std::string m41 = "4.1.M.L" + std::to_string(level);

    // Envelope follows structural stability => anchor to level gate.
    cpm.addTask(Task{w411,
                     "Masonry / cladding installation (L" + std::to_string(level) + ")",
                     4,
                     {structuralStabilityGate}});
    cpm.addTask(Task{w412, "Anchorage checks (L" + std::to_string(level) + ")", 1, {w411}});
    cpm.addTask(
        Task{m41, "Phase 4.1 Complete (Milestone) (L" + std::to_string(level) + ")", 0, {w412}});
}

static void addWindowsAndOpenings(SchedulerCPM &cpm, int level) {
    // Predecessor: 4.1.1 (per level)
    const std::string pred = "4.1.1.L" + std::to_string(level);

    const std::string w421 = "4.2.1.L" + std::to_string(level);
    const std::string w422 = "4.2.2.L" + std::to_string(level);
    const std::string m42 = "4.2.M.L" + std::to_string(level);

    cpm.addTask(Task{w421, "Frame installation (L" + std::to_string(level) + ")", 2, {pred}});
    cpm.addTask(Task{w422, "Glazing (L" + std::to_string(level) + ")", 2, {w421}});
    cpm.addTask(
        Task{m42, "Phase 4.2 Complete (Milestone) (L" + std::to_string(level) + ")", 0, {w422}});
}

int main() {
    try {
        SchedulerCPM cpm;

        // ============================================================
        // PHASE 0.1 — Contractual & Administrative Setup
        // ============================================================
        cpm.addTask(Task{"0.1.1", "Contract award", 2, {}});
        cpm.addTask(Task{"0.1.2", "Insurance and bonds", 3, {"0.1.1"}});
        cpm.addTask(Task{"0.1.3", "Authority notifications", 1, {"0.1.1"}});

        // ============================================================
        // PHASE 0.2 — Design & Information Readiness
        // ============================================================
        cpm.addTask(Task{"0.2.1", "Approved IFC drawings", 4, {"0.1.1"}});
        cpm.addTask(Task{"0.2.2", "Method statements approval", 2, {"0.1.1"}});
        cpm.addTask(Task{"0.2.3", "Construction program approval", 2, {"0.1.1"}});
        cpm.addTask(
            Task{"0.2.M", "Phase 0.2 Complete (Milestone)", 0, {"0.2.1", "0.2.2", "0.2.3"}});

        // ============================================================
        // PHASE 0.3 — Mobilization
        // ============================================================
        cpm.addTask(Task{"0.3.1", "Site possession", 1, {"0.2.3"}});
        cpm.addTask(Task{"0.3.2", "Temporary utilities setup", 2, {"0.2.3"}});
        cpm.addTask(Task{"0.3.3", "Site offices installation", 2, {"0.2.3"}});
        cpm.addTask(
            Task{"0.3.M", "Phase 0.3 Complete (Milestone)", 0, {"0.3.1", "0.3.2", "0.3.3"}});

        // ============================================================
        // PHASE 1.1 — Site Logistics
        // ============================================================
        cpm.addTask(Task{"1.1.1", "Hoarding and fencing", 2, {"0.3.3"}});
        cpm.addTask(Task{"1.1.2", "Access roads", 3, {"0.3.3"}});
        cpm.addTask(Task{"1.1.3", "Material storage zones", 1, {"0.3.3"}});
        cpm.addTask(
            Task{"1.1.M", "Phase 1.1 Complete (Milestone)", 0, {"1.1.1", "1.1.2", "1.1.3"}});

        // ============================================================
        // PHASE 1.2 — HSE Setup
        // ============================================================
        cpm.addTask(Task{"1.2.1", "Safety induction", 1, {"1.1.1"}});
        cpm.addTask(Task{"1.2.2", "Emergency arrangements", 1, {"1.1.1"}});
        cpm.addTask(Task{"1.2.3", "HSE plan implementation", 2, {"1.1.1"}});
        cpm.addTask(Task{"1.2.M", "Phase 1.2 Complete (HSE Gate)", 0, {"1.2.1", "1.2.2", "1.2.3"}});

        // ============================================================
        // PHASE 1 — COMPLETE (Gate into Phase 2)
        // ============================================================
        cpm.addTask(Task{"1.M", "Phase 1 Complete (Gate)", 0, {"1.1.M", "1.2.M"}});

        // ============================================================
        // PHASE 2.1 — Setting Out
        // ============================================================
        cpm.addTask(Task{"2.1.1", "Survey benchmarks", 1, {"1.M"}});
        cpm.addTask(Task{"2.1.2", "Gridline marking", 1, {"2.1.1"}});

        // ============================================================
        // PHASE 2.2 — Excavation
        // ============================================================
        cpm.addTask(Task{"2.2.1", "Bulk excavation", 3, {"2.1.2"}});
        cpm.addTask(Task{"2.2.2", "Trench excavation", 2, {"2.2.1"}});
        cpm.addTask(Task{"2.2.M", "Phase 2.2 Complete (Milestone)", 0, {"2.2.2"}});

        // ============================================================
        // PHASE 2.3 — Foundation Works (Strict FS sequence)
        // ============================================================
        cpm.addTask(Task{"2.3.1", "Blinding concrete", 1, {"2.2.M"}});
        cpm.addTask(Task{"2.3.2", "Reinforcement fixing", 2, {"2.3.1"}});
        cpm.addTask(Task{"2.3.3", "Formwork installation", 2, {"2.3.2"}});
        cpm.addTask(Task{"2.3.4", "Concrete casting", 1, {"2.3.3"}});
        cpm.addTask(Task{"2.3.M", "Phase 2.3 Complete (Milestone)", 0, {"2.3.4"}});

        // ============================================================
        // PHASE 2.4 — Foundation Inspection & Curing
        // ============================================================
        cpm.addTask(Task{"2.4.1", "Engineer inspection", 1, {"2.3.M"}});
        cpm.addTask(Task{"2.4.2", "Concrete curing period", 7, {"2.4.1"}});
        cpm.addTask(Task{"2.4.M", "Foundation cured (Gate)", 0, {"2.4.2"}});

        // ============================================================
        // PHASE 2.5 — Backfilling
        // Predecessor: 2.4.2 (as specified)
        // ============================================================
        cpm.addTask(Task{"2.5.1", "Approved backfill", 2, {"2.4.2"}});
        cpm.addTask(Task{"2.5.2", "Compaction testing", 1, {"2.5.1"}});
        cpm.addTask(Task{"2.5.M", "Phase 2.5 Complete (Milestone)", 0, {"2.5.2"}});

        // ============================================================
        // PHASE 3 — Superstructure (Option B: generate N floors)
        // Entry predecessor: 2.5.M
        // Cross-level rule: Level L>1 depends on Level (L-1) gate
        // ============================================================
        const int NUM_FLOORS = 3; // Change this parameter to generate N levels
        const FloorDurations D{}; // Adjust durations here if needed

        std::string pred = "2.5.M"; // Level 1 starts after Phase 2.5 complete
        for (int level = 1; level <= NUM_FLOORS; ++level) {
            pred = addFloorCycle(cpm, level, pred, D); // returns 3.L{level}.M
        }

        // PHASE 4.1 — Building Envelope: add external walls per level
        for (int level = 1; level <= NUM_FLOORS; ++level) {
            const std::string structuralGate = "3.L" + std::to_string(level) + ".M";
            addEnvelopeExternalWalls(cpm, level, structuralGate);
        }

        // PHASE 4.2 — Windows & Openings (per level)
        for (int level = 1; level <= NUM_FLOORS; ++level) {
            addWindowsAndOpenings(cpm, level);
        }

        auto res = cpm.compute();
        printResults(cpm, res.topoOrder, res.projectDuration);

        return 0;
    } catch (const std::exception &ex) {
        std::cerr << "ERROR: " << ex.what() << "\n";
        return 1;
    }
}