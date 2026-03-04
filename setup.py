#!/usr/bin/env python3
from setuptools import setup
from setuptools.command.build_py import build_py
import subprocess
import shutil
import os
from pathlib import Path

class BuildLibft(build_py):
    def run(self):
        super().run()

        pkg_dir = os.path.join(self.build_lib, "libft_py")
        temp_dir = "_temp_libft"

        print("🚀 Cloning and building Libft...")
        try:
            if os.path.exists(temp_dir):
                shutil.rmtree(temp_dir)

            # subprocess.run(["git", "clone", "https://github.com/QTimos/Libft.git", temp_dir], check=True) # when made public
            subprocess.run(["git", "clone", "git@github.com:QTimos/Libft", temp_dir], check=True)
            subprocess.run(["make", "-C", temp_dir, "shared"], check=True)

            so_source = os.path.join(temp_dir, "libft.so")
            print(f"📦 Copying {so_source} to {pkg_dir}")
            shutil.copy(so_source, pkg_dir)

            shutil.rmtree(temp_dir)
            print("✨ Libft compiled and bundled successfully!")

        except subprocess.CalledProcessError as e:
            print(f"❌ Build failed: {e}")
            raise e

setup(
    name="libft_py",
    version="0.1",
    packages=["libft_py"],
    cmdclass={'build_py': BuildLibft},
    package_data={'libft_py': ['libft.so']},
    include_package_data=True,
)
