import dengioo.common as common
import dengioo.scene as scene
import dengioo.timer as timer


speed = 4.0
def update(entity):
    delta = timer.get_delta()
    delta_s = delta / 1000.0
    entity.transform.rotation.y += delta_s * speed
    
    
