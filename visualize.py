# import pandas as pd
# import matplotlib.pyplot as plt
# import seaborn as sns
# import sys
# import numpy as np
# import os

# # Cài đặt font và style
# sns.set_theme(style="whitegrid")
# plt.rcParams.update({'font.size': 11})

# try:
#     df = pd.read_csv('benchmark_results.csv')
# except FileNotFoundError:
#     print("Error: benchmark_results.csv not found.")
#     sys.exit(1)
    
# OUTPUT_DIR = "images"
# os.makedirs(OUTPUT_DIR, exist_ok=True)

# # --- 1. BIỂU ĐỒ ĐƯỜNG: THỜI GIAN THỰC THI (Execution Time) ---
# # Vẽ riêng cho từng Scenario để dễ nhìn
# scenarios = df['Scenario'].unique()

# for sc in scenarios:
#     df_sc = df[df['Scenario'] == sc]
    
#     plt.figure(figsize=(10, 6))
#     sns.lineplot(
#         data=df_sc, 
#         x="Threads", 
#         y="Time(s)", 
#         hue="Algorithm", 
#         style="Algorithm", 
#         markers=True, 
#         dashes=False,
#         linewidth=2.5,
#         markersize=8
#     )
    
#     plt.title(f'Scalability Analysis: Execution Time ({sc})')
#     plt.ylabel('Time (seconds) - Lower is Better')
#     plt.xlabel('Number of Threads')
#     plt.xscale('log', base=2) # Trục X logarit cơ số 2 để các điểm 1,2,4,8 cách đều
#     plt.xticks([1, 2, 4, 8, 16, 32, 64], [1, 2, 4, 8, 16, 32, 64]) # Label rõ ràng
#     plt.grid(True, which="both", ls="-", alpha=0.5)
#     plt.tight_layout()
#     plt.savefig(os.path.join(OUTPUT_DIR, f'line_time_{sc}.png'), dpi=300)
#     print(f"Saved line_time_{sc}.png")
#     plt.close()

# # --- 2. BIỂU ĐỒ ĐƯỜNG: TĂNG TỐC (SPEEDUP) ---
# # Speedup(N) = Time(1) / Time(N)
# # Cần tính toán Speedup từ dữ liệu thô

# # Tạo DataFrame mới để chứa Speedup
# speedup_rows = []

# for sc in scenarios:
#     for algo in df['Algorithm'].unique():
#         # Lấy thời gian chạy tại 1 thread (Baseline)
#         base_row = df[(df['Scenario'] == sc) & (df['Algorithm'] == algo) & (df['Threads'] == 1)]
        
#         if not base_row.empty:
#             t1 = base_row['Time(s)'].values[0] # Lấy giá trị đầu tiên
            
#             # Lấy tất cả các dòng của algo/scenario này
#             algo_data = df[(df['Scenario'] == sc) & (df['Algorithm'] == algo)]
            
#             for index, row in algo_data.iterrows():
#                 tn = row['Time(s)']
#                 speedup = t1 / tn if tn > 0 else 0
#                 speedup_rows.append({
#                     'Algorithm': algo,
#                     'Scenario': sc,
#                     'Threads': row['Threads'],
#                     'Speedup': speedup
#                 })

# df_speedup = pd.DataFrame(speedup_rows)

# # Vẽ biểu đồ Speedup
# for sc in scenarios:
#     df_sc = df_speedup[df_speedup['Scenario'] == sc]
    
#     plt.figure(figsize=(10, 6))
    
#     # Vẽ đường lý tưởng (Ideal Linear Speedup)
#     plt.plot([1, 64], [1, 64], 'k--', label='Ideal Linear', alpha=0.5)
    
#     sns.lineplot(
#         data=df_sc, 
#         x="Threads", 
#         y="Speedup", 
#         hue="Algorithm", 
#         style="Algorithm", 
#         markers=True, 
#         dashes=False,
#         linewidth=2.5,
#         markersize=8
#     )
    
#     plt.title(f'Speedup Analysis ({sc}) - Higher is Better')
#     plt.ylabel('Speedup (T1 / Tn)')
#     plt.xlabel('Number of Threads')
#     plt.xscale('log', base=2)
#     plt.yscale('log', base=2) # Speedup cũng thường xem tốt trên log scale
#     plt.xticks([1, 2, 4, 8, 16, 32, 64], [1, 2, 4, 8, 16, 32, 64])
#     plt.yticks([1, 2, 4, 8, 16, 32, 64], [1, 2, 4, 8, 16, 32, 64])
#     plt.grid(True, which="both", ls="-", alpha=0.5)
#     plt.legend()
#     plt.tight_layout()
#     plt.savefig(os.path.join(OUTPUT_DIR, f'line_speedup_{sc}.png'), dpi=300)
#     print(f"Saved line_speedup_{sc}.png")
#     plt.close()

import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import sys
import os

sns.set_theme(style="whitegrid")
plt.rcParams.update({'font.size': 12})

OUTPUT_DIR = "images"
os.makedirs(OUTPUT_DIR, exist_ok=True)

try:
    df = pd.read_csv('benchmark_results.csv')
except FileNotFoundError:
    print("Error: benchmark_results.csv not found.")
    sys.exit(1)

if df.empty:
    print("Error: CSV file is empty.")
    sys.exit(1)

scenarios = df['Scenario'].unique()

for sc in scenarios:
    df_sc = df[df['Scenario'] == sc]
    
    plt.figure(figsize=(10, 6))
    sns.lineplot(
        data=df_sc, 
        x="Threads", 
        y="Time(s)", 
        hue="Algorithm", 
        style="Algorithm",
        markers=True, dashes=False, linewidth=2.5, markersize=9
    )
    
    plt.title(f'Scalability: Execution Time ({sc})')
    plt.ylabel('Time (s) - Lower is Better')
    plt.xlabel('Number of Threads')
    plt.xscale('log', base=2)
    threads_val = sorted(df_sc['Threads'].unique())
    plt.xticks(threads_val, threads_val)
    plt.grid(True, which="both", ls="-", alpha=0.5)
    
    save_path = os.path.join(OUTPUT_DIR, f'line_time_{sc}.png')
    plt.savefig(save_path, dpi=300, bbox_inches='tight')
    print(f"Saved {save_path}")
    plt.close()

speedup_rows = []

for sc in scenarios:
    for algo in df['Algorithm'].unique():
        base_data = df[(df['Scenario'] == sc) & (df['Algorithm'] == algo) & (df['Threads'] == 1)]
        
        if base_data.empty:
            print(f"Warning: No baseline (Threads=1) for {algo} in {sc}. Skipping speedup calc.")
            continue
            
        t1 = base_data.iloc[0]['Time(s)']
        
        algo_data = df[(df['Scenario'] == sc) & (df['Algorithm'] == algo)]
        for _, row in algo_data.iterrows():
            tn = row['Time(s)']
            speedup = t1 / tn if tn > 0 else 0
            speedup_rows.append({
                'Algorithm': algo,
                'Scenario': sc,
                'Threads': row['Threads'],
                'Speedup': speedup
            })

if not speedup_rows:
    print("No speedup data could be calculated (missing Thread=1 data).")
else:
    df_speedup = pd.DataFrame(speedup_rows)
    
    for sc in scenarios:
        df_sc = df_speedup[df_speedup['Scenario'] == sc]
        if df_sc.empty: continue

        plt.figure(figsize=(10, 6))
        
        max_t = df_sc['Threads'].max()
        plt.plot([1, max_t], [1, max_t], 'k--', label='Ideal Linear', alpha=0.5)
        
        sns.lineplot(
            data=df_sc, 
            x="Threads", y="Speedup", 
            hue="Algorithm", style="Algorithm",
            markers=True, dashes=False, linewidth=2.5, markersize=9
        )
        
        plt.title(f'Speedup Analysis ({sc})')
        plt.ylabel('Speedup (T1 / Tn)')
        plt.xlabel('Number of Threads')
        plt.xscale('log', base=2)
        plt.yscale('log', base=2)
        
        threads_val = sorted(df_sc['Threads'].unique())
        plt.xticks(threads_val, threads_val)
        plt.yticks(threads_val, threads_val)
        
        plt.grid(True, which="both", ls="-", alpha=0.5)
        plt.legend()
        
        save_path = os.path.join(OUTPUT_DIR, f'line_speedup_{sc}.png')
        plt.savefig(save_path, dpi=300, bbox_inches='tight')
        print(f"Saved {save_path}")
        plt.close()