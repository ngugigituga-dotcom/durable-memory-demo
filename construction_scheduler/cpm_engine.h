#ifndef CPM_ENGINE_H
#define CPM_ENGINE_H

#include "scheduler_types.h"
#include <limits>
#include <queue>
#include <stdexcept>
#include <unordered_map>

namespace construction_scheduler {

static constexpr int INF = std::numeric_limits<int>::max();

class CpmEngine {
  public:
    void addTask(const Task &t) {
        if (tasks_.count(t.id)) {
            throw std::runtime_error("Duplicate task id: " + t.id);
        }
        tasks_[t.id] = t;
    }

    CpmResult compute() {
        CpmResult result;

        try {
            result.topoOrder = topoSortOrThrow();
            forwardPass(result.topoOrder);
            result.projectDuration = computeProjectDuration(result.topoOrder);
            backwardPass(result.topoOrder, result.projectDuration);
            computeTotalFloat(result.topoOrder);

            // Populate tasks in stable sorted order (topological order)
            result.tasks.reserve(result.topoOrder.size());
            for (const auto &taskId : result.topoOrder) {
                result.tasks.push_back(tasks_.at(taskId));
            }

            result.isValid = true;
        } catch (const std::exception &ex) {
            result.isValid = false;
            result.errorMessage = ex.what();
        }

        return result;
    }

    const Task &task(const std::string &id) const { return tasks_.at(id); }

    const std::unordered_map<std::string, Task> &getAllTasks() const { return tasks_; }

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
            throw std::runtime_error("Cycle detected in dependency graph");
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

} // namespace construction_scheduler

#endif // CPM_ENGINE_H
