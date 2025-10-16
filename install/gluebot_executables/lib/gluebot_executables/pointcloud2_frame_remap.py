#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import PointCloud2
import time 
from tf2_ros import Buffer, TransformListener

class PointCloudRemapper(Node):
    def __init__(self):
        super().__init__("pointcloud_remapper")
        # TF buffer and listener
        self.tf_buffer = Buffer()
        self.tf_listener = TransformListener(self.tf_buffer, self)
        time.sleep(0.5) #allow TF to populate before first callback

        self.sub = self.create_subscription(PointCloud2,"rgbd_camera/points",self.callback,10)
        self.pub = self.create_publisher(PointCloud2,"rgbd_camera/points_fixed",10)

        self.get_logger().info("pointcloud_remapper_node started ...")


    def callback(self,msg):     
        cloud_frame = "camera_link" # The source frame
        target_frame = "base_link" # Target frame
        stamp = rclpy.time.Time() # Use the message time

        #robust way to ensure frequency matches /tf Hz
        try:
            #get /tf publish frequency
            transform = self.tf_buffer.lookup_transform(
                target_frame, #target
                cloud_frame, #source
                stamp)  #latest available message
            msg.header.frame_id = cloud_frame
            msg.header.stamp = transform.header.stamp #match /tf Hz
            self.pub.publish(msg) #publish in sync with /tf
        except Exception as e:
            pass #temporary
            # self.get_logger().warn(f"Transform not available. {e}")



            

def main(args=None):
    
    #First_line
    rclpy.init(args=args) #start ROS2 communication

    #create node
    node = PointCloudRemapper()      

    #spin_function
    rclpy.spin(node) #makes program run continuously 

    #Last_line
    # node.destroy_node() #kills node
    rclpy.shutdown() #end ROS2 communication

if __name__ == "__main__": #construct
    main()
