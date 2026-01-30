// Construction Schedule Visualizer
// Loads and displays CPM schedule from JSON

class ScheduleVisualizer {
    constructor() {
        this.schedule = null;
        this.filteredTasks = [];
        this.selectedTask = null;
        this.collapsedPhases = new Set();
        this.zoomLevel = 1.0; // pixels per time unit
        this.showCriticalOnly = false;
        
        // Refresh mechanism state
        this.autoRefreshEnabled = true;
        this.refreshIntervalMs = 1000; // Check every 1 second
        this.refreshIntervalId = null;
        this.lastModified = null;
        this.scheduleUrl = '../construction_schedule.json';
        
        this.initEventListeners();
        this.loadDefaultSchedule();
        this.startAutoRefresh();
    }

    initEventListeners() {
        // Refresh controls
        document.getElementById('refresh-now').addEventListener('click', () => {
            this.manualRefresh();
        });

        document.getElementById('auto-refresh').addEventListener('change', (e) => {
            this.autoRefreshEnabled = e.target.checked;
            if (this.autoRefreshEnabled) {
                this.startAutoRefresh();
                this.showToast('Auto-refresh enabled', 'success');
            } else {
                this.stopAutoRefresh();
                this.showToast('Auto-refresh disabled', 'info');
            }
        });

        // File upload
        document.getElementById('json-upload').addEventListener('change', (e) => {
            this.loadScheduleFromFile(e.target.files[0]);
        });

        // Zoom controls
        document.getElementById('zoom-in').addEventListener('click', () => {
            this.zoomLevel *= 1.5;
            this.renderGanttChart();
        });

        document.getElementById('zoom-out').addEventListener('click', () => {
            this.zoomLevel /= 1.5;
            this.renderGanttChart();
        });

        // Collapse/Expand
        document.getElementById('collapse-all').addEventListener('click', () => {
            this.collapseAllPhases();
        });

        document.getElementById('expand-all').addEventListener('click', () => {
            this.expandAllPhases();
        });

        // Critical path filter
        document.getElementById('show-critical-only').addEventListener('click', () => {
            this.showCriticalOnly = true;
            this.filterTasks();
        });

        document.getElementById('show-all').addEventListener('click', () => {
            this.showCriticalOnly = false;
            this.filterTasks();
        });

        // Search filter
        document.getElementById('search-filter').addEventListener('input', (e) => {
            this.filterTasks();
        });

        // Critical checkbox filter
        document.getElementById('critical-filter').addEventListener('change', (e) => {
            this.showCriticalOnly = e.target.checked;
            this.filterTasks();
        });

        // Phase filter
        document.getElementById('phase-filter').addEventListener('change', (e) => {
            this.filterTasks();
        });
        
        // View toggle buttons (Details vs Dependency Graph)
        document.getElementById('show-details-view').addEventListener('click', () => {
            this.showDetailsView();
        });
        
        document.getElementById('show-graph-view').addEventListener('click', () => {
            this.showGraphView();
        });
    }

    async loadDefaultSchedule() {
        try {
            // First, try to load schedule_error.json to check if there's an error state
            const errorResponse = await fetch('../schedule_error.json');
            if (errorResponse.ok) {
                const errorData = await errorResponse.json();
                this.displayError(errorData);
                this.updateRefreshStatus('Error state detected');
                return;
            }
        } catch (error) {
            // No error file, proceed to load normal schedule
        }

        try {
            const response = await fetch(this.scheduleUrl);
            if (response.ok) {
                // Store Last-Modified header for file watching
                this.lastModified = response.headers.get('Last-Modified');
                
                const data = await response.json();
                this.loadSchedule(data);
                this.updateRefreshStatus('Loaded successfully');
            } else {
                this.showPlaceholder('Load a schedule.json file to begin');
                this.updateRefreshStatus('Waiting for file...');
            }
        } catch (error) {
            this.showPlaceholder('Load a schedule.json file to begin');
            this.updateRefreshStatus('Waiting for file...');
        }
    }

    loadScheduleFromFile(file) {
        if (!file) return;

        const reader = new FileReader();
        reader.onload = (e) => {
            try {
                const data = JSON.parse(e.target.result);
                this.loadSchedule(data);
            } catch (error) {
                alert('Error parsing JSON file: ' + error.message);
            }
        };
        reader.readAsText(file);
    }

    loadSchedule(data) {
        // Remove error banner if it exists
        const errorBanner = document.getElementById('error-banner');
        if (errorBanner) {
            errorBanner.remove();
        }
        
        // Restore normal UI visibility
        document.getElementById('gantt-chart').style.display = 'block';
        document.getElementById('task-details').style.display = 'block';
        
        this.schedule = data;
        this.selectedTask = null;
        this.collapsedPhases.clear();
        
        // Update project duration display
        document.getElementById('project-duration').textContent = 
            `(Duration: ${data.projectDuration} time units)`;

        // Populate phase filter
        this.populatePhaseFilter();

        // Initial render
        this.filterTasks();
    }

    populatePhaseFilter() {
        const phases = new Set();
        this.schedule.tasks.forEach(task => {
            const phase = task.id.split('.')[0];
            phases.add(phase);
        });

        const select = document.getElementById('phase-filter');
        select.innerHTML = '<option value="all">All Phases</option>';
        
        Array.from(phases).sort().forEach(phase => {
            const option = document.createElement('option');
            option.value = phase;
            option.textContent = `Phase ${phase}`;
            select.appendChild(option);
        });
    }

    filterTasks() {
        if (!this.schedule) return;

        const searchText = document.getElementById('search-filter').value.toLowerCase();
        const selectedPhase = document.getElementById('phase-filter').value;

        this.filteredTasks = this.schedule.tasks.filter(task => {
            // Critical path filter
            if (this.showCriticalOnly && !task.critical) {
                return false;
            }

            // Search filter
            if (searchText && 
                !task.id.toLowerCase().includes(searchText) && 
                !task.name.toLowerCase().includes(searchText)) {
                return false;
            }

            // Phase filter
            if (selectedPhase !== 'all' && !task.id.startsWith(selectedPhase + '.')) {
                return false;
            }

            return true;
        });

        this.renderTaskList();
        this.renderGanttChart();
    }

    renderTaskList() {
        const container = document.getElementById('task-list');
        container.innerHTML = '';

        // Group tasks by phase
        const phaseGroups = this.groupTasksByPhase(this.filteredTasks);

        phaseGroups.forEach(({ phase, tasks }) => {
            // Phase header
            const phaseHeader = document.createElement('div');
            phaseHeader.className = 'task-item phase-header';
            phaseHeader.textContent = `Phase ${phase} (${tasks.length} tasks)`;
            phaseHeader.addEventListener('click', () => {
                this.togglePhase(phase);
            });
            container.appendChild(phaseHeader);

            // Phase tasks
            tasks.forEach(task => {
                const taskItem = this.createTaskListItem(task);
                if (this.collapsedPhases.has(phase)) {
                    taskItem.classList.add('collapsed');
                }
                container.appendChild(taskItem);
            });
        });
    }

    groupTasksByPhase(tasks) {
        const groups = {};
        tasks.forEach(task => {
            const phase = task.id.split('.')[0];
            if (!groups[phase]) {
                groups[phase] = [];
            }
            groups[phase].push(task);
        });

        return Object.keys(groups).sort().map(phase => ({
            phase,
            tasks: groups[phase]
        }));
    }

    createTaskListItem(task) {
        const item = document.createElement('div');
        item.className = 'task-item' + (task.critical ? ' critical' : '');
        if (this.selectedTask && this.selectedTask.id === task.id) {
            item.classList.add('selected');
        }

        const idElem = document.createElement('div');
        idElem.className = 'task-id';
        idElem.textContent = task.id;

        const nameElem = document.createElement('div');
        nameElem.className = 'task-name';
        nameElem.textContent = task.name;

        const durationElem = document.createElement('div');
        durationElem.className = 'task-duration';
        durationElem.textContent = `Duration: ${task.duration} | ES: ${task.ES} | EF: ${task.EF}`;

        item.appendChild(idElem);
        item.appendChild(nameElem);
        item.appendChild(durationElem);

        item.addEventListener('click', () => {
            this.selectTask(task);
        });

        return item;
    }

    togglePhase(phase) {
        if (this.collapsedPhases.has(phase)) {
            this.collapsedPhases.delete(phase);
        } else {
            this.collapsedPhases.add(phase);
        }
        this.renderTaskList();
        this.renderGanttChart();
    }

    collapseAllPhases() {
        const phases = new Set(this.filteredTasks.map(t => t.id.split('.')[0]));
        this.collapsedPhases = new Set(phases);
        this.renderTaskList();
        this.renderGanttChart();
    }

    expandAllPhases() {
        this.collapsedPhases.clear();
        this.renderTaskList();
        this.renderGanttChart();
    }

    renderGanttChart() {
        if (!this.schedule || this.filteredTasks.length === 0) {
            const container = document.getElementById('gantt-container');
            container.innerHTML = '<p style="text-align: center; padding: 2rem; color: #999;">No tasks to display</p>';
            return;
        }

        const canvas = document.getElementById('gantt-canvas');
        const ctx = canvas.getContext('2d');

        // Get visible tasks (excluding collapsed)
        const visibleTasks = this.filteredTasks.filter(task => {
            const phase = task.id.split('.')[0];
            return !this.collapsedPhases.has(phase);
        });

        // Calculate dimensions
        const rowHeight = 30;
        const labelWidth = 250;
        const chartWidth = Math.ceil(this.schedule.projectDuration * this.zoomLevel);
        const totalWidth = labelWidth + chartWidth + 50;
        const totalHeight = visibleTasks.length * rowHeight + 60; // +60 for header

        // Set canvas size
        canvas.width = totalWidth;
        canvas.height = totalHeight;

        // Clear canvas
        ctx.fillStyle = '#fafafa';
        ctx.fillRect(0, 0, totalWidth, totalHeight);

        // Draw timeline header
        this.drawTimelineHeader(ctx, labelWidth, chartWidth);

        // Draw grid lines
        this.drawGrid(ctx, labelWidth, chartWidth, visibleTasks.length, rowHeight);

        // Draw tasks
        visibleTasks.forEach((task, index) => {
            const y = 60 + index * rowHeight;
            this.drawTaskRow(ctx, task, y, labelWidth, rowHeight);
        });

        // Add click handler for canvas
        canvas.onclick = (e) => {
            const rect = canvas.getBoundingClientRect();
            const x = e.clientX - rect.left;
            const y = e.clientY - rect.top;
            this.handleCanvasClick(x, y, visibleTasks, labelWidth, rowHeight);
        };

        // Add hover effect
        canvas.onmousemove = (e) => {
            const rect = canvas.getBoundingClientRect();
            const x = e.clientX - rect.left;
            const y = e.clientY - rect.top;
            
            const taskIndex = Math.floor((y - 60) / rowHeight);
            if (taskIndex >= 0 && taskIndex < visibleTasks.length) {
                const task = visibleTasks[taskIndex];
                const barStart = labelWidth + task.ES * this.zoomLevel;
                const barWidth = task.duration * this.zoomLevel;
                
                if (x >= barStart && x <= barStart + barWidth) {
                    canvas.style.cursor = 'pointer';
                    return;
                }
            }
            canvas.style.cursor = 'default';
        };
    }

    drawTimelineHeader(ctx, labelWidth, chartWidth) {
        const headerHeight = 40;
        
        // Background
        ctx.fillStyle = '#ecf0f1';
        ctx.fillRect(0, 0, labelWidth + chartWidth + 50, headerHeight);

        // Label area
        ctx.fillStyle = '#2c3e50';
        ctx.font = 'bold 12px sans-serif';
        ctx.fillText('Task ID / Name', 10, 25);

        // Timeline markers
        ctx.fillStyle = '#555';
        ctx.font = '11px sans-serif';
        const step = this.zoomLevel < 5 ? 10 : (this.zoomLevel < 15 ? 5 : 1);
        
        for (let t = 0; t <= this.schedule.projectDuration; t += step) {
            const x = labelWidth + t * this.zoomLevel;
            
            // Vertical line
            ctx.strokeStyle = '#bdc3c7';
            ctx.beginPath();
            ctx.moveTo(x, headerHeight);
            ctx.lineTo(x, headerHeight + 5);
            ctx.stroke();

            // Time label
            ctx.fillText(t.toString(), x - 10, 25);
        }
    }

    drawGrid(ctx, labelWidth, chartWidth, rowCount, rowHeight) {
        const startY = 60;
        
        // Horizontal lines
        ctx.strokeStyle = '#e0e0e0';
        ctx.lineWidth = 1;
        for (let i = 0; i <= rowCount; i++) {
            const y = startY + i * rowHeight;
            ctx.beginPath();
            ctx.moveTo(0, y);
            ctx.lineTo(labelWidth + chartWidth + 50, y);
            ctx.stroke();
        }

        // Vertical lines (timeline grid)
        ctx.strokeStyle = '#f0f0f0';
        const step = this.zoomLevel < 5 ? 10 : (this.zoomLevel < 15 ? 5 : 1);
        for (let t = 0; t <= this.schedule.projectDuration; t += step) {
            const x = labelWidth + t * this.zoomLevel;
            ctx.beginPath();
            ctx.moveTo(x, startY);
            ctx.lineTo(x, startY + rowCount * rowHeight);
            ctx.stroke();
        }
    }

    drawTaskRow(ctx, task, y, labelWidth, rowHeight) {
        // Draw label
        ctx.fillStyle = '#2c3e50';
        ctx.font = 'bold 11px sans-serif';
        ctx.fillText(task.id, 10, y + 12);
        
        ctx.fillStyle = '#555';
        ctx.font = '10px sans-serif';
        const truncatedName = task.name.length > 30 ? task.name.substring(0, 27) + '...' : task.name;
        ctx.fillText(truncatedName, 10, y + 24);

        // Draw bar (Start = ES, End = EF)
        const barStart = labelWidth + task.ES * this.zoomLevel;
        const barWidth = task.duration * this.zoomLevel;
        const barHeight = 18;
        const barY = y + (rowHeight - barHeight) / 2;

        // Bar color based on critical path
        if (task.critical) {
            ctx.fillStyle = '#e74c3c';
        } else {
            ctx.fillStyle = '#3498db';
        }

        // Draw rounded rectangle
        this.roundRect(ctx, barStart, barY, barWidth, barHeight, 3);
        ctx.fill();

        // Highlight if selected
        if (this.selectedTask && this.selectedTask.id === task.id) {
            ctx.strokeStyle = '#2c3e50';
            ctx.lineWidth = 2;
            this.roundRect(ctx, barStart - 1, barY - 1, barWidth + 2, barHeight + 2, 3);
            ctx.stroke();
        }

        // Draw ES/EF labels on bar (if space available)
        if (barWidth > 40) {
            ctx.fillStyle = 'white';
            ctx.font = 'bold 9px sans-serif';
            ctx.fillText(`${task.ES}`, barStart + 4, barY + 12);
            ctx.fillText(`${task.EF}`, barStart + barWidth - 18, barY + 12);
        }
    }

    roundRect(ctx, x, y, width, height, radius) {
        ctx.beginPath();
        ctx.moveTo(x + radius, y);
        ctx.lineTo(x + width - radius, y);
        ctx.quadraticCurveTo(x + width, y, x + width, y + radius);
        ctx.lineTo(x + width, y + height - radius);
        ctx.quadraticCurveTo(x + width, y + height, x + width - radius, y + height);
        ctx.lineTo(x + radius, y + height);
        ctx.quadraticCurveTo(x, y + height, x, y + height - radius);
        ctx.lineTo(x, y + radius);
        ctx.quadraticCurveTo(x, y, x + radius, y);
        ctx.closePath();
    }

    handleCanvasClick(x, y, visibleTasks, labelWidth, rowHeight) {
        const taskIndex = Math.floor((y - 60) / rowHeight);
        
        if (taskIndex >= 0 && taskIndex < visibleTasks.length) {
            const task = visibleTasks[taskIndex];
            const barStart = labelWidth + task.ES * this.zoomLevel;
            const barWidth = task.duration * this.zoomLevel;
            
            // Check if click is on the bar
            if (x >= barStart && x <= barStart + barWidth) {
                this.selectTask(task);
            }
        }
    }

    selectTask(task) {
        this.selectedTask = task;
        this.renderTaskList();
        this.renderGanttChart();
        this.showTaskDetails(task);
        
        // Update dependency graph if graph view is active
        const graphView = document.getElementById('dependency-graph');
        if (graphView.style.display !== 'none') {
            this.renderDependencyGraph(task);
        }
    }

    showTaskDetails(task) {
        const container = document.getElementById('task-details');
        
        // Derive successors list from schedule data
        const successors = this.getSuccessors(task.id);
        
        // Critical is consistently derived from TF=0
        const isCritical = (task.TF === 0);
        
        const html = `
            <div class="detail-group">
                <h3>${task.id}</h3>
                <div class="detail-row">
                    <span class="detail-label">Name:</span>
                    <span class="detail-value">${task.name}</span>
                </div>
                <div class="detail-row">
                    <span class="detail-label">Duration:</span>
                    <span class="detail-value">${task.duration} time units</span>
                </div>
            </div>

            <div class="detail-group">
                <h3>CPM Metrics</h3>
                <div class="detail-row">
                    <span class="detail-label">Early Start (ES):</span>
                    <span class="detail-value">${task.ES}</span>
                </div>
                <div class="detail-row">
                    <span class="detail-label">Early Finish (EF):</span>
                    <span class="detail-value">${task.EF}</span>
                </div>
                <div class="detail-row">
                    <span class="detail-label">Late Start (LS):</span>
                    <span class="detail-value">${task.LS}</span>
                </div>
                <div class="detail-row">
                    <span class="detail-label">Late Finish (LF):</span>
                    <span class="detail-value">${task.LF}</span>
                </div>
                <div class="detail-row">
                    <span class="detail-label">Total Float (TF):</span>
                    <span class="detail-value">${task.TF}</span>
                </div>
                <div class="detail-row">
                    <span class="detail-label">Critical:</span>
                    <span class="detail-value ${isCritical ? 'critical' : ''}">
                        ${isCritical ? 'YES (TF = 0, Critical Path)' : 'NO (TF > 0)'}
                    </span>
                </div>
            </div>

            <div class="detail-group">
                <h3>Dependencies</h3>
                <div class="dependency-section">
                    <h4>Predecessors</h4>
                    ${task.preds.length > 0 
                        ? `<ul class="predecessor-list">
                            ${task.preds.map(p => `<li><a href="#" class="task-link" data-task-id="${p}">${p}</a></li>`).join('')}
                           </ul>`
                        : '<p style="color: #999; margin: 0.5rem 0;">No predecessors</p>'}
                </div>
                <div class="dependency-section">
                    <h4>Successors</h4>
                    ${successors.length > 0 
                        ? `<ul class="successor-list">
                            ${successors.map(s => `<li><a href="#" class="task-link" data-task-id="${s}">${s}</a></li>`).join('')}
                           </ul>`
                        : '<p style="color: #999; margin: 0.5rem 0;">No successors</p>'}
                </div>
            </div>
        `;

        container.innerHTML = html;
        
        // Add click handlers for task links (navigate to predecessor/successor)
        container.querySelectorAll('.task-link').forEach(link => {
            link.addEventListener('click', (e) => {
                e.preventDefault();
                const taskId = e.target.getAttribute('data-task-id');
                const linkedTask = this.schedule.tasks.find(t => t.id === taskId);
                if (linkedTask) {
                    this.selectTask(linkedTask);
                    // Scroll to task in list
                    this.scrollToTaskInList(taskId);
                }
            });
        });
    }
    
    getSuccessors(taskId) {
        // Derive successors by finding all tasks that have this task as a predecessor
        if (!this.schedule) return [];
        
        const successors = [];
        this.schedule.tasks.forEach(task => {
            if (task.preds.includes(taskId)) {
                successors.push(task.id);
            }
        });
        
        return successors.sort();
    }
    
    scrollToTaskInList(taskId) {
        // Find and scroll to task in the left panel
        const taskItems = document.querySelectorAll('.task-item');
        taskItems.forEach(item => {
            const idElem = item.querySelector('.task-id');
            if (idElem && idElem.textContent === taskId) {
                item.scrollIntoView({ behavior: 'smooth', block: 'center' });
            }
        });
    }

    displayError(errorData) {
        // Hide normal UI elements
        document.getElementById('gantt-chart').style.display = 'none';
        document.getElementById('task-list').innerHTML = '';
        document.getElementById('task-details').style.display = 'none';
        document.getElementById('dependency-graph').style.display = 'none';
        
        // Create error banner
        const errorBanner = document.createElement('div');
        errorBanner.id = 'error-banner';
        errorBanner.className = 'error-banner';
        
        const error = errorData.error;
        let errorIcon = '⚠️';
        if (error.type === 'cycle_detected') {
            errorIcon = '🔄';
        } else if (error.type === 'unknown_predecessor') {
            errorIcon = '❓';
        }
        
        errorBanner.innerHTML = `
            <div class="error-header">
                <span class="error-icon">${errorIcon}</span>
                <h2>Schedule Validation Error</h2>
            </div>
            <div class="error-body">
                <p class="error-type"><strong>Error Type:</strong> ${this.formatErrorType(error.type)}</p>
                <p class="error-message"><strong>Message:</strong> ${error.message}</p>
                ${error.offending_tasks && error.offending_tasks.length > 0 ? `
                    <p class="error-tasks"><strong>Affected Tasks:</strong> ${error.offending_tasks.join(', ')}</p>
                ` : ''}
            </div>
            <div class="error-footer">
                <p>Please fix the schedule configuration and regenerate.</p>
            </div>
        `;
        
        // Insert error banner at the top of content area
        const contentArea = document.querySelector('.content-area');
        contentArea.insertBefore(errorBanner, contentArea.firstChild);
        
        // Clear schedule data
        this.schedule = null;
        this.selectedTask = null;
    }
    
    formatErrorType(type) {
        const typeMap = {
            'cycle_detected': 'Cyclic Dependency Detected',
            'unknown_predecessor': 'Unknown Predecessor',
            'validation_error': 'Validation Error'
        };
        return typeMap[type] || type;
    }

    showPlaceholder(message) {
        const container = document.getElementById('task-details');
        container.innerHTML = `<p class="placeholder">${message}</p>`;
    }
    
    // ========================================
    // Component 8.1: Dependency Graph View
    // ========================================
    
    showDetailsView() {
        document.getElementById('task-details').style.display = 'block';
        document.getElementById('dependency-graph').style.display = 'none';
        document.getElementById('show-details-view').classList.add('active');
        document.getElementById('show-graph-view').classList.remove('active');
    }
    
    showGraphView() {
        document.getElementById('task-details').style.display = 'none';
        document.getElementById('dependency-graph').style.display = 'block';
        document.getElementById('show-details-view').classList.remove('active');
        document.getElementById('show-graph-view').classList.add('active');
        
        // Regenerate graph for current task
        if (this.selectedTask) {
            this.renderDependencyGraph(this.selectedTask);
        }
    }
    
    renderDependencyGraph(task) {
        const container = document.getElementById('dependency-graph');
        
        if (!task || !this.schedule) {
            container.innerHTML = '<p class="placeholder">Click a task to see dependency graph</p>';
            return;
        }
        
        // Generate Mermaid graph syntax
        const mermaidCode = this.generateMermaidGraph(task);
        
        // Create container for mermaid
        const graphId = 'mermaid-graph-' + Date.now();
        container.innerHTML = `
            <div class="graph-header">
                <h3>Dependency Graph: ${task.id}</h3>
                <p class="graph-subtitle">${task.name}</p>
            </div>
            <div class="graph-container">
                <div class="mermaid" id="${graphId}">${mermaidCode}</div>
            </div>
            <div class="graph-legend">
                <div class="legend-item">
                    <span class="legend-box legend-selected"></span> Selected Task
                </div>
                <div class="legend-item">
                    <span class="legend-box legend-predecessor"></span> Predecessors (1 hop)
                </div>
                <div class="legend-item">
                    <span class="legend-box legend-successor"></span> Successors (1 hop)
                </div>
                <div class="legend-item">
                    <span class="legend-box legend-critical"></span> Critical Path (TF=0)
                </div>
            </div>
        `;
        
        // Render mermaid diagram
        try {
            mermaid.run({ nodes: [document.getElementById(graphId)] });
        } catch (error) {
            console.error('Mermaid rendering error:', error);
            container.innerHTML = '<p class="error">Failed to render dependency graph</p>';
        }
    }
    
    generateMermaidGraph(task) {
        // Get predecessors and successors
        const predecessors = this.getPredecessorTasks(task.id);
        const successors = this.getSuccessorTasks(task.id);
        
        // Build Mermaid flowchart syntax
        let mermaid = 'graph LR\n';
        
        // Define node styles
        mermaid += '    classDef selectedNode fill:#3498db,stroke:#2980b9,stroke-width:3px,color:#fff\n';
        mermaid += '    classDef predecessorNode fill:#95a5a6,stroke:#7f8c8d,stroke-width:2px,color:#fff\n';
        mermaid += '    classDef successorNode fill:#2ecc71,stroke:#27ae60,stroke-width:2px,color:#fff\n';
        mermaid += '    classDef criticalNode fill:#e74c3c,stroke:#c0392b,stroke-width:2px,color:#fff\n';
        
        // Add predecessor nodes and edges
        predecessors.forEach(pred => {
            const predLabel = this.formatNodeLabel(pred);
            const predClass = pred.TF === 0 ? 'criticalNode' : 'predecessorNode';
            mermaid += `    ${this.escapeId(pred.id)}["${predLabel}"]:::${predClass}\n`;
            mermaid += `    ${this.escapeId(pred.id)} --> ${this.escapeId(task.id)}\n`;
        });
        
        // Add selected task node
        const taskLabel = this.formatNodeLabel(task);
        const taskClass = task.TF === 0 ? 'criticalNode selectedNode' : 'selectedNode';
        mermaid += `    ${this.escapeId(task.id)}["${taskLabel}"]:::${taskClass}\n`;
        
        // Add successor nodes and edges
        successors.forEach(succ => {
            const succLabel = this.formatNodeLabel(succ);
            const succClass = succ.TF === 0 ? 'criticalNode' : 'successorNode';
            mermaid += `    ${this.escapeId(succ.id)}["${succLabel}"]:::${succClass}\n`;
            mermaid += `    ${this.escapeId(task.id)} --> ${this.escapeId(succ.id)}\n`;
        });
        
        return mermaid;
    }
    
    getPredecessorTasks(taskId) {
        // Get actual task objects for predecessors (1 hop only)
        const task = this.schedule.tasks.find(t => t.id === taskId);
        if (!task) return [];
        
        return task.preds
            .map(predId => this.schedule.tasks.find(t => t.id === predId))
            .filter(t => t !== undefined);
    }
    
    getSuccessorTasks(taskId) {
        // Get actual task objects for successors (1 hop only)
        const successorIds = this.getSuccessors(taskId);
        return successorIds
            .map(succId => this.schedule.tasks.find(t => t.id === succId))
            .filter(t => t !== undefined);
    }
    
    formatNodeLabel(task) {
        // Format node label: ID + truncated name
        const maxNameLength = 20;
        let name = task.name;
        if (name.length > maxNameLength) {
            name = name.substring(0, maxNameLength - 3) + '...';
        }
        return `${task.id}\\n${name}`;
    }
    
    escapeId(id) {
        // Escape special characters for Mermaid node IDs
        return 'node_' + id.replace(/[^a-zA-Z0-9]/g, '_');
    }

    // ========================================
    // Refresh Mechanism (Component 5)
    // ========================================

    startAutoRefresh() {
        if (this.refreshIntervalId) {
            clearInterval(this.refreshIntervalId);
        }

        this.refreshIntervalId = setInterval(() => {
            if (this.autoRefreshEnabled) {
                this.checkForUpdates();
            }
        }, this.refreshIntervalMs);

        this.updateRefreshStatus('Auto-refresh active');
    }

    stopAutoRefresh() {
        if (this.refreshIntervalId) {
            clearInterval(this.refreshIntervalId);
            this.refreshIntervalId = null;
        }
        this.updateRefreshStatus('Auto-refresh disabled');
    }

    async checkForUpdates() {
        try {
            // Use HEAD request to check Last-Modified without downloading file
            const response = await fetch(this.scheduleUrl, { method: 'HEAD' });
            
            if (!response.ok) {
                return;
            }

            const currentModified = response.headers.get('Last-Modified');
            
            // If file has been modified, reload it
            if (currentModified && this.lastModified && currentModified !== this.lastModified) {
                console.log('File changed detected, reloading...');
                this.lastModified = currentModified;
                await this.reloadSchedule();
            }
        } catch (error) {
            // Silently fail for auto-refresh checks
            console.debug('Auto-refresh check failed:', error.message);
        }
    }

    async manualRefresh() {
        this.updateRefreshStatus('Refreshing...');
        
        try {
            await this.reloadSchedule();
            this.showToast('Schedule refreshed successfully', 'success');
        } catch (error) {
            this.showToast('Failed to refresh: ' + error.message, 'error');
            this.updateRefreshStatus('Refresh failed');
        }
    }

    async reloadSchedule() {
        try {
            const response = await fetch(this.scheduleUrl + '?_=' + Date.now()); // Cache bust
            
            if (!response.ok) {
                throw new Error('Failed to load schedule');
            }

            this.lastModified = response.headers.get('Last-Modified');
            const data = await response.json();
            
            const oldDuration = this.schedule ? this.schedule.projectDuration : 0;
            const oldTaskCount = this.schedule ? this.schedule.tasks.length : 0;
            
            this.loadSchedule(data);
            
            // Show notification about changes
            if (oldDuration !== data.projectDuration || oldTaskCount !== data.tasks.length) {
                this.showToast(
                    `Updated: ${data.tasks.length} tasks, ${data.projectDuration} time units`,
                    'success'
                );
            }
            
            this.updateRefreshStatus('Updated just now');
        } catch (error) {
            throw error;
        }
    }

    updateRefreshStatus(message) {
        const statusElem = document.getElementById('refresh-status');
        statusElem.textContent = message;
        statusElem.className = 'refresh-status' + (this.autoRefreshEnabled ? ' active' : '');
    }

    showToast(message, type = 'info') {
        const toast = document.getElementById('toast');
        toast.textContent = message;
        toast.className = `toast ${type} show`;
        
        setTimeout(() => {
            toast.classList.remove('show');
        }, 3000);
    }
}

// Initialize visualizer when page loads
document.addEventListener('DOMContentLoaded', () => {
    new ScheduleVisualizer();
});
