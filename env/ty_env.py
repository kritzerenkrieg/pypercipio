import os
import sys
import warnings
import platform

current_dir = os.path.dirname(os.path.abspath(__file__))
env_subdir = 'TyLibrary'
lib_dir = os.path.join(current_dir, env_subdir)

# Also check the build directory
build_dir = os.path.join(os.path.expanduser('~'), 'Documents', 'Percipio_build', 'Release', 'TyLibrary')
if not os.path.exists(lib_dir) and os.path.exists(build_dir):
    lib_dir = build_dir

try:
    if os.path.exists(lib_dir) and os.path.isdir(lib_dir):
        system_name = platform.system()
        
        if system_name == 'Linux':
            # Linux系统使用LD_LIBRARY_PATH
            ld_library_path = os.environ.get('LD_LIBRARY_PATH', '')
            if ld_library_path:
                new_ld_path = f"{lib_dir}:{ld_library_path}"
            else:
                new_ld_path = lib_dir
            os.environ['LD_LIBRARY_PATH'] = new_ld_path
            
            # 动态加载器可能需要重新加载配置
            if sys.platform == 'linux' and 'LD_LIBRARY_PATH' in os.environ:
                try:
                    os.putenv('LD_LIBRARY_PATH', os.environ['LD_LIBRARY_PATH'])
                except Exception as e:
                    warnings.warn(f"Failed to update LD_LIBRARY_PATH: {str(e)}", RuntimeWarning)
        elif system_name == 'Windows':
            # Windows系统使用PATH
            path_env = os.environ.get('PATH', '')
            path_sep = ';'  # Windows路径分隔符
            
            # Add SDK DLL path
            sdk_dll_path = os.path.join(os.environ.get('PERCIPIO_SDK', 'c:\\Program Files\\Percipio_SDK'), 'API', 'cpp', 'Release', 'bin')
            paths_to_add = [sdk_dll_path, lib_dir]
            
            # 避免重复添加路径
            for path_to_add in paths_to_add:
                if os.path.exists(path_to_add) and path_to_add not in path_env.split(path_sep):
                    if path_env:
                        new_path = f"{path_to_add}{path_sep}{path_env}"
                    else:
                        new_path = path_to_add
                    path_env = new_path
                    
            os.environ['PATH'] = path_env
            try:
                os.putenv('PATH', path_env)
            except Exception as e:
                warnings.warn(f"Failed to update PATH: {str(e)}", RuntimeWarning)
            
            # For Python 3.8+, use add_dll_directory to load DLLs
            if hasattr(os, 'add_dll_directory'):
                for path_to_add in paths_to_add:
                    if os.path.exists(path_to_add):
                        try:
                            os.add_dll_directory(path_to_add)
                        except Exception as e:
                            warnings.warn(f"Failed to add DLL directory {path_to_add}: {str(e)}", RuntimeWarning)
        else:
            # 其他Unix-like系统（如macOS）的处理
            warnings.warn("Unsupported OS for library path manipulation", RuntimeWarning)
    else:
        warnings.warn(f"Library directory not found: {lib_dir}", RuntimeWarning)
except Exception as e:
    warnings.warn(f"Failed to configure library path: {str(e)}", RuntimeWarning)

# Add the parent directory to sys.path so Python can find TyLibrary module
if os.path.exists(lib_dir):
    parent_dir = os.path.dirname(lib_dir)
    if parent_dir not in sys.path:
        sys.path.insert(0, parent_dir)

# 注意：Linux下需要先设置环境变量再导入模块
try:
    import TyLibrary.TyCameraPy
except ImportError as e:
    warnings.warn(f"Failed to import module: {str(e)}", RuntimeWarning)