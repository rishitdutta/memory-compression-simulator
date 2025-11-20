import csv
import matplotlib.pyplot as plt
import matplotlib.gridspec as gridspec

# 1. Load Data using Standard CSV (No Pandas required)
times = []
events = [] # 'Hit', 'Fault', 'Compress'
page_ids = []
sizes = []

try:
    with open("sim_data.csv", "r") as f:
        reader = csv.DictReader(f)
        for row in reader:
            times.append(int(row['Time']))
            events.append(row['Type'])
            page_ids.append(int(row['PageID']))
            sizes.append(int(row['Size']))
except FileNotFoundError:
    print("Error: Run the C program first to generate sim_data.csv!")
    exit()

# Setup the Dashboard
fig = plt.figure(figsize=(14, 8))
gs = gridspec.GridSpec(2, 2, height_ratios=[2, 1])
fig.suptitle('Memory Compression Simulator Dashboard', fontsize=16, fontweight='bold')

# --- CHART 1: Memory Access Heatmap (Scatter) ---
ax1 = plt.subplot(gs[0, :]) # Span top row

# Separate data for plotting
hit_x, hit_y = [], []
comp_x, comp_y = [], []

for t, e, p in zip(times, events, page_ids):
    if e == 'Hit':
        hit_x.append(t)
        hit_y.append(p)
    elif e == 'Compress':
        comp_x.append(t)
        comp_y.append(p)

ax1.scatter(hit_x, hit_y, c='green', alpha=0.6, label='Page Hit', s=50)
ax1.scatter(comp_x, comp_y, c='red', marker='x', label='Compression/Eviction', s=80)

ax1.set_title('Memory Access Patterns & Evictions')
ax1.set_ylabel('Virtual Page ID (0-64)')
ax1.set_xlabel('Simulation Time (Step)')
ax1.legend()
ax1.grid(True, alpha=0.3)

# --- CHART 2: Compression Efficiency ---
ax2 = plt.subplot(gs[1, 0])
# Filter only compression sizes
comp_sizes = [s for e, s in zip(events, sizes) if e == 'Compress']

if comp_sizes:
    ax2.bar(range(len(comp_sizes)), comp_sizes, color='orange')
    ax2.axhline(y=4096, color='blue', linestyle='--', label='Original Size (4KB)')
    ax2.set_title('Compressed Page Sizes')
    ax2.set_ylabel('Bytes')
    ax2.set_xlabel('Eviction Event #')
    ax2.legend()

# --- CHART 3: Summary Metrics ---
ax3 = plt.subplot(gs[1, 1])
ax3.axis('off')

total_ops = len(times)
hit_count = events.count('Hit')
fault_count = total_ops - hit_count
avg_size = sum(comp_sizes) / len(comp_sizes) if comp_sizes else 0

text_str = f"""
SIMULATION SUMMARY
------------------
Total Memory Ops:  {total_ops}
Page Hits:         {hit_count}
Page Faults:       {fault_count}
Hit Rate:          {(hit_count/total_ops*100):.2f}%

AVG Compressed Size: {avg_size:.0f} bytes
Target Size:         4096 bytes
Avg Space Saving:    {(1 - avg_size/4096)*100:.2f}%
"""
ax3.text(0.1, 0.5, text_str, fontsize=12, family='monospace', va='center')

plt.tight_layout()
plt.show()