import dengioo.common as common
import dengioo.scene as scene
import dengioo.timer as timer
import math


def update(entity):
    current = timer.get_current()
    pingpong = math.sin(current / 1000.0)
    entity.transform.position.x = pingpong * 5.0

