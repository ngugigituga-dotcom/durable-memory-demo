#ifndef VISUALIZER_H
#define VISUALIZER_H

#include "cpm_engine.h"
#include "gantt_exporter.h"
#include "schedule_builder.h"
#include "scheduler_types.h"
#include <iostream>
#include <map>

namespace construction_scheduler {

class Visualizer {
  public:
    explicit Visualizer(const ScheduleParameters &params) : params_(params) {}

    // Set duration overrides from config
    void setDurationOverrides(const std::map<std::string, int> &overrides) {
        durationOverrides_ = overrides;
    }

    // Run full visualization workflow
    bool visualize(bool exportCSV = true, bool exportJSON = true, bool exportMermaid = true,
                   bool printConsole = true) {
        std::cout << "=== Construction Scheduler Visualization ===\n";
        std::cout << "Parameters: " << params_.numFloors << " floors\n";
        if (!durationOverrides_.empty()) {
            std::cout << "Duration overrides: " << durationOverrides_.size() << " tasks\n";
        }
        std::cout << "\n";

        // Build schedule
        ScheduleBuilder builder(params_);
        builder.setDurationOverrides(durationOverrides_);
        CpmEngine cpm = builder.buildSchedule();

        // Compute CPM
        std::cout << "Computing CPM...\n";
        CpmResult result = cpm.compute();

        if (!result.isValid) {
            std::cerr << "\nERROR: Schedule is invalid\n";
            std::cerr << "Reason: " << result.errorMessage << "\n";
            std::cerr << "\nExporting error information...\n";

            // Export error information to JSON
            const std::string errorFile = "schedule_error.json";
            if (GanttExporter::exportErrorJSON(result, errorFile)) {
                std::cerr << "Error details exported to: " << errorFile << "\n";
            }

            std::cerr << "\nNo charts will be generated.\n";
            return false;
        }

        std::cout << "Schedule is valid. Generating outputs...\n\n";

        // Print to console
        if (printConsole) {
            GanttExporter::printCPMTable(cpm, result);
            GanttExporter::printGanttChart(cpm, result);
        }

        // Export CSV
        if (exportCSV) {
            std::string csvFile = "construction_schedule.csv";
            if (GanttExporter::exportToCSV(cpm, result, csvFile)) {
                std::cout << "✓ Exported to: " << csvFile << "\n";
            }
        }

        // Export JSON
        if (exportJSON) {
            std::string jsonFile = "construction_schedule.json";
            if (GanttExporter::exportToJSON(cpm, result, jsonFile)) {
                std::cout << "✓ Exported to: " << jsonFile << "\n";
            }
        }

        // Export Mermaid
        if (exportMermaid) {
            std::string mermaidFile = "construction_schedule.mmd";
            if (GanttExporter::exportToMermaid(cpm, result, mermaidFile)) {
                std::cout << "✓ Exported to: " << mermaidFile << "\n";
            }
        }

        std::cout << "\nVisualization complete.\n";
        return true;
    }

    // Update parameters and re-visualize (exports on parameter change)
    void updateParameters(const ScheduleParameters &newParams) {
        params_ = newParams;
        std::cout << "\nParameters updated. Re-running visualization...\n";
        visualize(); // Triggers export on parameter change
    }

  private:
    ScheduleParameters params_;
    std::map<std::string, int> durationOverrides_;
};

} // namespace construction_scheduler

#endif // VISUALIZER_H
