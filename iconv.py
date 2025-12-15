from pathlib import Path

# --- 配置区域 ---
# 设定目标文件夹 ('.' 代表当前目录)
TARGET_DIR = Path('.') 

# 设定要转换的文件后缀 (例如: *.txt, *.csv, *.cpp)
FILE_PATTERN = "*.s" 

# 设定编码 (GB18030 兼容 GBK 和 GB2312)
SRC_ENCODING = 'gb18030'
DST_ENCODING = 'utf-8'

def batch_convert():
    # 使用 glob 查找文件
    # 如果想包含所有子文件夹，请把下面的 .glob 改为 .rglob
    files = list(TARGET_DIR.rglob(FILE_PATTERN))
    
    if not files:
        print(f"在 {TARGET_DIR.resolve()} 下没有找到 {FILE_PATTERN} 文件。")
        return

    print(f"找到 {len(files)} 个文件，准备开始转换...\n")

    for file_path in files:
        try:
            # 1. 读取内容 (Pathlib 自动处理打开和关闭)
            content = file_path.read_text(encoding=SRC_ENCODING)
            
            # 2. 写入内容 (覆盖原文件，如需另存为可修改 file_path)
            file_path.write_text(content, encoding=DST_ENCODING)
            
            print(f"[成功] {file_path.name}")
            
        except UnicodeDecodeError:
            print(f"[跳过] {file_path.name} (可能已经是 UTF-8 或非 GBK 编码)")
        except Exception as e:
            print(f"[出错] {file_path.name}: {e}")

if __name__ == "__main__":
    batch_convert()