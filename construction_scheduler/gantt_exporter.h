#ifndef GANTT_EXPORTER_H
#define GANTT_EXPORTER_H

#include "cpm_engine.h"
#include "scheduler_types.h"
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace construction_scheduler {

class GanttExporter {
  public:
    // Export to CSV format with atomic write (write temp + rename)
    static bool exportToCSV(const CpmEngine &cpm, const CpmResult &result,
                            const std::string &filename) {
        if (!result.isValid) {
            std::cerr << "Cannot export invalid schedule: " << result.errorMessage << "\n";
            return false;
        }

        // Write to temporary file first (atomic write pattern)
        std::string tempFile = filename + ".tmp";
        std::ofstream file(tempFile);
        if (!file) {
            std::cerr << "Failed to open file: " << tempFile << "\n";
            return false;
        }

        // CSV header - note: lowercase column names match spec
        file << "id,name,duration,ES,EF,LS,LF,TF,critical,preds\n";

        // Write tasks in stable sorted order
        for (const auto &t : result.tasks) {
            // Format predecessors as semicolon-separated list
            std::string predsStr;
            for (size_t i = 0; i < t.preds.size(); ++i) {
                if (i > 0)
                    predsStr += ";";
                predsStr += t.preds[i];
            }

            file << escapeCSV(t.id) << "," << escapeCSV(t.name) << "," << t.duration << "," << t.ES
                 << "," << t.EF << "," << t.LS << "," << t.LF << "," << t.TF << ","
                 << (t.isCritical() ? "YES" : "NO") << "," << escapeCSV(predsStr) << "\n";
        }

        file.close();

        // Atomic rename (POSIX rename is atomic)
        if (std::rename(tempFile.c_str(), filename.c_str()) != 0) {
            std::cerr << "Failed to rename temp file to: " << filename << "\n";
            std::remove(tempFile.c_str()); // Clean up temp file
            return false;
        }

        return true;
    }

    // Export to JSON format with atomic write (write temp + rename)
    static bool exportToJSON(const CpmEngine &cpm, const CpmResult &result,
                             const std::string &filename) {
        if (!result.isValid) {
            std::cerr << "Cannot export invalid schedule: " << result.errorMessage << "\n";
            return false;
        }

        // Write to temporary file first (atomic write pattern)
        std::string tempFile = filename + ".tmp";
        std::ofstream file(tempFile);
        if (!file) {
            std::cerr << "Failed to open file: " << tempFile << "\n";
            return false;
        }

        file << "{\n";
        file << "  \"projectDuration\": " << result.projectDuration << ",\n";
        file << "  \"tasks\": [\n";

        // Write tasks array
        for (size_t i = 0; i < result.tasks.size(); ++i) {
            const auto &t = result.tasks[i];

            file << "    {\n";
            file << "      \"id\": " << escapeJSON(t.id) << ",\n";
            file << "      \"name\": " << escapeJSON(t.name) << ",\n";
            file << "      \"duration\": " << t.duration << ",\n";
            file << "      \"ES\": " << t.ES << ",\n";
            file << "      \"EF\": " << t.EF << ",\n";
            file << "      \"LS\": " << t.LS << ",\n";
            file << "      \"LF\": " << t.LF << ",\n";
            file << "      \"TF\": " << t.TF << ",\n";
            file << "      \"critical\": " << (t.isCritical() ? "true" : "false") << ",\n";
            file << "      \"preds\": [";

            for (size_t j = 0; j < t.preds.size(); ++j) {
                if (j > 0)
                    file << ", ";
                file << escapeJSON(t.preds[j]);
            }

            file << "]\n";
            file << "    }";

            if (i < result.tasks.size() - 1) {
                file << ",";
            }
            file << "\n";
        }

        file << "  ]\n";
        file << "}\n";

        file.close();

        // Atomic rename (POSIX rename is atomic)
        if (std::rename(tempFile.c_str(), filename.c_str()) != 0) {
            std::cerr << "Failed to rename temp file to: " << filename << "\n";
            std::remove(tempFile.c_str()); // Clean up temp file
            return false;
        }

        return true;
    }

    // Export error information to JSON format with atomic write
    static bool exportErrorJSON(const CpmResult &result, const std::string &filename) {
        if (result.isValid) {
            std::cerr << "Cannot export error for valid schedule\n";
            return false;
        }

        // Write to temporary file first (atomic write pattern)
        std::string tempFile = filename + ".tmp";
        std::ofstream file(tempFile);
        if (!file) {
            std::cerr << "Failed to open file: " << tempFile << "\n";
            return false;
        }

        // Determine error type from message
        std::string errorType = "validation_error";
        if (result.errorMessage.find("cycle") != std::string::npos ||
            result.errorMessage.find("Cycle") != std::string::npos) {
            errorType = "cycle_detected";
        } else if (result.errorMessage.find("Unknown") != std::string::npos ||
                   result.errorMessage.find("unknown") != std::string::npos ||
                   result.errorMessage.find("predecessor") != std::string::npos) {
            errorType = "unknown_predecessor";
        }

        file << "{\n";
        file << "  \"error\": {\n";
        file << "    \"type\": " << escapeJSON(errorType) << ",\n";
        file << "    \"message\": " << escapeJSON(result.errorMessage) << ",\n";
        file << "    \"offending_tasks\": [";

        // Extract task IDs mentioned in error message
        // This is a simple heuristic - look for patterns like "Task 'ID'"
        std::vector<std::string> offendingTasks;
        std::string msg = result.errorMessage;
        size_t pos = 0;
        while ((pos = msg.find("'", pos)) != std::string::npos) {
            size_t endPos = msg.find("'", pos + 1);
            if (endPos != std::string::npos) {
                offendingTasks.push_back(msg.substr(pos + 1, endPos - pos - 1));
                pos = endPos + 1;
            } else {
                break;
            }
        }

        for (size_t i = 0; i < offendingTasks.size(); ++i) {
            if (i > 0)
                file << ", ";
            file << escapeJSON(offendingTasks[i]);
        }

        file << "]\n";
        file << "  }\n";
        file << "}\n";

        file.close();

        // Atomic rename (POSIX rename is atomic)
        if (std::rename(tempFile.c_str(), filename.c_str()) != 0) {
            std::cerr << "Failed to rename temp file to: " << filename << "\n";
            std::remove(tempFile.c_str()); // Clean up temp file
            return false;
        }

        return true;
    }

    // Export to Mermaid Gantt chart format
    static bool exportToMermaid(const CpmEngine &cpm, const CpmResult &result,
                                const std::string &filename) {
        if (!result.isValid) {
            std::cerr << "Cannot export invalid schedule: " << result.errorMessage << "\n";
            return false;
        }

        std::ofstream file(filename);
        if (!file) {
            std::cerr << "Failed to open file: " << filename << "\n";
            return false;
        }

        file << "```mermaid\n";
        file << "gantt\n";
        file << "    title Construction Schedule (CPM)\n";
        file << "    dateFormat  X\n";
        file << "    axisFormat %d\n\n";

        // Group by phase
        std::string currentPhase;
        for (const auto &t : result.tasks) {
            // Extract phase from ID
            std::string phase = extractPhase(t.id);
            if (phase != currentPhase) {
                file << "    section " << phase << "\n";
                currentPhase = phase;
            }

            std::string taskLine = "    " + escapeMermaid(t.name) + " :";

            if (t.isCritical()) {
                taskLine += "crit, ";
            }

            taskLine += escapeMermaid(t.id) + ", " + std::to_string(t.ES) + ", " +
                        std::to_string(t.duration);

            file << taskLine << "\n";
        }

        file << "```\n";
        file.close();
        return true;
    }

    // Print text-based Gantt chart to console
    static void printGanttChart(const CpmEngine &cpm, const CpmResult &result, int maxWidth = 80) {
        if (!result.isValid) {
            std::cout << "Cannot display invalid schedule: " << result.errorMessage << "\n";
            return;
        }

        std::cout << "\n=== GANTT CHART (Timeline) ===\n\n";

        const int labelWidth = 40;
        const int chartWidth = maxWidth - labelWidth - 10;
        const int projectDuration = result.projectDuration;

        // Scale factor
        double scale = static_cast<double>(chartWidth) / projectDuration;

        std::cout << std::left << std::setw(labelWidth) << "Task" << std::setw(10) << "ES-EF"
                  << "Timeline\n";
        std::cout << std::string(maxWidth, '-') << "\n";

        for (const auto &t : result.tasks) {
            // Task label
            std::string label = t.name;
            if (label.length() > labelWidth - 1) {
                label = label.substr(0, labelWidth - 4) + "...";
            }

            // Time range
            std::ostringstream timeRange;
            timeRange << t.ES << "-" << t.EF;

            // Draw timeline bar
            int startPos = static_cast<int>(t.ES * scale);
            int barLen = std::max(1, static_cast<int>(t.duration * scale));

            std::string timeline(chartWidth, ' ');
            char barChar = t.isCritical() ? '#' : '=';
            for (int i = 0; i < barLen && (startPos + i) < chartWidth; ++i) {
                timeline[startPos + i] = barChar;
            }

            std::cout << std::left << std::setw(labelWidth) << label << std::setw(10)
                      << timeRange.str() << timeline << "\n";
        }

        std::cout << "\n# = Critical Path, = = Non-critical\n";
        std::cout << "Project Duration: " << projectDuration << " time units\n\n";
    }

    // Print CPM table
    static void printCPMTable(const CpmEngine &cpm, const CpmResult &result) {
        if (!result.isValid) {
            std::cout << "Cannot display invalid schedule: " << result.errorMessage << "\n";
            return;
        }

        std::cout << "\n=== CPM ANALYSIS ===\n\n";
        std::cout << "Project Duration: " << result.projectDuration << " time units\n\n";

        std::cout << std::left << std::setw(14) << "ID" << std::setw(38) << "Name" << std::setw(6)
                  << "Dur" << std::setw(6) << "ES" << std::setw(6) << "EF" << std::setw(6) << "LS"
                  << std::setw(6) << "LF" << std::setw(6) << "TF" << "Critical\n";
        std::cout << std::string(90, '-') << "\n";

        for (const auto &t : result.tasks) {

            std::string name = t.name;
            if (name.length() > 37) {
                name = name.substr(0, 34) + "...";
            }

            std::cout << std::left << std::setw(14) << t.id << std::setw(38) << name << std::setw(6)
                      << t.duration << std::setw(6) << t.ES << std::setw(6) << t.EF << std::setw(6)
                      << t.LS << std::setw(6) << t.LF << std::setw(6) << t.TF
                      << (t.isCritical() ? "YES" : "NO") << "\n";
        }
        std::cout << "\n";
    }

  private:
    static std::string escapeCSV(const std::string &s) {
        if (s.find(',') != std::string::npos || s.find('"') != std::string::npos ||
            s.find('\n') != std::string::npos) {
            std::string escaped = "\"";
            for (char c : s) {
                if (c == '"')
                    escaped += "\"\"";
                else
                    escaped += c;
            }
            escaped += "\"";
            return escaped;
        }
        return s;
    }

    static std::string escapeJSON(const std::string &s) {
        std::string escaped = "\"";
        for (char c : s) {
            switch (c) {
            case '"':
                escaped += "\\\"";
                break;
            case '\\':
                escaped += "\\\\";
                break;
            case '\b':
                escaped += "\\b";
                break;
            case '\f':
                escaped += "\\f";
                break;
            case '\n':
                escaped += "\\n";
                break;
            case '\r':
                escaped += "\\r";
                break;
            case '\t':
                escaped += "\\t";
                break;
            default:
                if (c < 32) {
                    // Control characters
                    char buf[7];
                    snprintf(buf, sizeof(buf), "\\u%04x", (unsigned char)c);
                    escaped += buf;
                } else {
                    escaped += c;
                }
            }
        }
        escaped += "\"";
        return escaped;
    }

    static std::string escapeMermaid(const std::string &s) {
        std::string result = s;
        // Replace special characters that might break Mermaid syntax
        for (char &c : result) {
            if (c == ':' || c == ';' || c == '#')
                c = '-';
        }
        return result;
    }

    static std::string extractPhase(const std::string &id) {
        // Extract phase number (e.g., "0", "1", "2", "3", "4" from task IDs)
        if (id.empty())
            return "Unknown";

        size_t dotPos = id.find('.');
        if (dotPos != std::string::npos) {
            return "Phase " + id.substr(0, dotPos);
        }
        return "Phase " + std::string(1, id[0]);
    }
};

} // namespace construction_scheduler

#endif // GANTT_EXPORTER_H
