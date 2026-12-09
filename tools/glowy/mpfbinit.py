import sys, os
sys.path.insert(0, "/home/claude/mh/mpfb2/src")
import bpy
_ud="/home/claude/mh/userdata"; os.makedirs(_ud,exist_ok=True)
def _ep(package, path="", create=False):
    p=os.path.join(_ud,path) if path else _ud
    if create: os.makedirs(p,exist_ok=True)
    return p
bpy.utils.extension_path_user=_ep
import mpfb
_defs={"mpfb_shelf_label":"MPFB","mpfb_shelf_name":"MPFB","mpfb_second_root":"","mh_user_data":"","mh_auto_user_data":False,"mpfb_user_data":"","mpfb_notice_for_ui":"","mpfb_notice_for_ui_text":""}
mpfb.get_preference=lambda name: _defs.get(name)
mpfb.MPFB_CONTEXTUAL_INFORMATION={'__package__':'mpfb','__package_short__':'mpfb','__file__':mpfb.__file__,'SERVICES':{}}
class _CM:
    @classmethod
    def add_class(cls, c): return c
    @classmethod
    def isinitialized(cls): return True
    @classmethod
    def get_classes(cls): return []
mpfb.ClassManager=_CM

from mpfb.services.humanservice import HumanService
from mpfb.services.targetservice import TargetService
from mpfb.entities.objectproperties import HumanObjectProperties
