#include "pch.h"
#include "Inference_Modle.h"

InferenceModle::InferenceModle(std::string onnxPath):m_onnxPath{onnxPath}
{
    this->net = cv::dnn::readNetFromONNX(m_onnxPath);//加载模型
    if (net.empty()) {
        std::cout << "YOLOv8 ONNX 模型加载失败\n" << std::endl;
    }
    else {
        std::cout << "YOLOv8 ONNX 模型加载成功\n" << std::endl;
    }

    cv::setNumThreads(std::thread::hardware_concurrency()); // CPU 多线程
}

InferenceModle::~InferenceModle()
{
}


void InferenceModle::init(std::map<int, float> confidence, int class_count)
{
    //加载ini文件置信度 和 类别个数
    confidence_threshold_ = confidence;
    m_class_count = class_count;
}

 //获取类别个数
bool InferenceModle::GetClassNum(cv::Mat& frame) {
    float x_factor, y_factor;
    int top, left;
    cv::Mat image;
    letterBox(frame, model_input_width_, image, x_factor, y_factor, top, left);

    //1. 图像预处理
    cv::Mat blob = cv::dnn::blobFromImage(
        image, 1 / 255.0,
        cv::Size(model_input_width_, model_input_height_),
        cv::Scalar(), true, false);
    net.setInput(blob);

    //2. 推理
    std::vector<cv::String> output_nmaes = net.getUnconnectedOutLayersNames();
    cv::Mat preds = net.forward(output_nmaes[0]);

    int num_channels = preds.size[1];  // class + 4

    int num_classes = num_channels - 4;//类别个数
    if (num_classes != m_class_count) {
        AfxMessageBox(L"模型类别数量与ini文件类别数量不一致，请联系开发人员,确认onnx与ini是否匹配！！！");
        return false;
    }

    return true;
}



void InferenceModle::detect(cv::Mat& frame, std::vector<detect_result>& result)
{
    float x_factor, y_factor;
    int top, left;
    cv::Mat image;
    letterBox(frame, model_input_width_, image, x_factor, y_factor, top, left);

    //1. 图像预处理
    cv::Mat blob = cv::dnn::blobFromImage(
        image, 1 / 255.0,
        cv::Size(model_input_width_, model_input_height_),
        cv::Scalar(), true, false);
    net.setInput(blob);

    // ----- 推理计时开始 -----
    //auto t0 = std::chrono::high_resolution_clock::now();

    //2. 推理
    std::vector<cv::String> output_nmaes = net.getUnconnectedOutLayersNames();
    cv::Mat preds = net.forward(output_nmaes[0]);

    //auto t1 = std::chrono::high_resolution_clock::now();
    //auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    //std::cout << "推理耗时: " << ms << " ms" << std::endl;
    
    int num_channels = preds.size[1];  // 7
    int num_points = preds.size[2];    // 8400
    float* data = (float*)preds.data;

    int num_classes = num_channels - 4;//类别个数
    std::vector<float> scores(num_channels);

    std::vector<cv::Rect> boxes;  //
    std::vector<int> classIds;
    std::vector<float> confidences;

    boxes.reserve(num_points);  //预留空间
    classIds.reserve(num_points);
    confidences.reserve(num_points);

    // 3. 遍历每个预测点
    for (int i = 0; i < num_points; i++)
    {
        float cx = data[0 * num_points + i]; //中心坐标
        float cy = data[1 * num_points + i];
        float ow = data[2 * num_points + i];   //宽高
        float oh = data[3 * num_points + i];

        //找出最大类别得分和对应类别id
        //动态读取类别得分
        for (int c = 0; c < num_classes; c++) {
            scores[c] = data[(4 + c) * num_points + i];
        }
        auto max_it = std::max_element(scores.begin(), scores.end());//找出最大类别得分和对应类别id
        int class_id = std::distance(scores.begin(), max_it);
        float confidence = *max_it;

        //if (confidence < confidence_threshold_[class_id]) //比较类置信度最大的是否超过该下限
            //continue;

        // 乘以缩放因子 还原到 原图坐标
        int x = static_cast<int>((cx - 0.5f * ow - left) / x_factor); //（中心点 转到 左上角的顶点坐标）
        int y = static_cast<int>((cy - 0.5f * oh - top) / y_factor);
        int width = static_cast<int>(ow / x_factor);
        int height = static_cast<int>(oh / y_factor);

        /*std::cout << "cx=" << cx
            << " cy=" << cy
            << " w=" << ow
            << " h=" << oh
            << "  -> x=" << x << " y=" << y
            << " width=" << width << " height=" << height
            << std::endl;*/

        boxes.emplace_back(x, y, width, height);
        classIds.push_back(class_id);
        confidences.push_back(confidence);

        /*boxes[index].x = x;  boxes[index].y = y;
        boxes[index].width = width;  boxes[index].height = height;
        classIds[index] = class_id;
        confidences[index] = confidence;*/
    }

    /*float min_confidence = confidence_threshold_[0];//选出类别最小的置信度下限
    for (auto& pt : confidence_threshold_) {
        min_confidence = std::min(pt.second, min_confidence);
    }*/

    // 4. NMS
    std::vector<int> indices; //下标
    cv::dnn::NMSBoxes(boxes, confidences, default_confidence, nms_threshold_, indices);

    // 5. 保存检测结果
    for (int idx : indices) {
        detect_result dr; 
        dr.classId = classIds[idx];
        if (confidences[idx] < confidence_threshold_[dr.classId]) continue;
        dr.confidence = confidences[idx];       
        dr.box = boxes[idx];
        
        result.push_back(dr);
    }
}

void InferenceModle::draw_frame(cv::Mat& frame, std::vector<detect_result>& results)
{
    for (const auto& dr : results) {
        // 绘制红色边框
        cv::rectangle(frame, dr.box, cv::Scalar(0, 0, 255), 2);

        // 类别名（英文或拼音）
        std::string className;
        //if (dr.classId == 0) className = "bianxing";
        //else if (dr.classId == 1) className = "yiwu";
        //else className = "zhangwu";

        className = std::to_string(dr.classId);

        // 置信度，保留两位小数
        char buf[32];
        snprintf(buf, sizeof(buf), "%.2f", dr.confidence);

        std::string label = className + ":" + buf;
        //std::cout << "[class_id:" << dr.classId << "]->类别名:" << className << " 置信度=" << dr.confidence << std::endl;
        // 绘制标签背景与文字
        int baseLine = 0;
        cv::Size labelSize = cv::getTextSize(label, cv::FONT_HERSHEY_SIMPLEX, 0.6, 1, &baseLine);

        cv::rectangle(frame,
            cv::Point(dr.box.x, dr.box.y - labelSize.height - baseLine),
            cv::Point(dr.box.x + labelSize.width, dr.box.y),
            cv::Scalar(255, 0, 0), cv::FILLED);

        cv::putText(frame, label, cv::Point(dr.box.x, dr.box.y - baseLine),
            cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 1);
    }
}

cv::Mat InferenceModle::letterBox(const cv::Mat& src, int new_shape, cv::Mat& dst, float& x_factor, float& y_factor, int& top, int& left)
{
    int original_h = src.rows; //原图宽高
    int original_w = src.cols;

    //取比值小的，也就是找宽和高中大的那个
    float r = std::min((float)new_shape / original_w, (float)new_shape / original_h);

    int new_unpad_w = std::round(original_w * r);//缩放之后的宽高尺寸
    int new_unpad_h = std::round(original_h * r);

    x_factor = r; //缩放因子
    y_factor = r;

    int dw = new_shape - new_unpad_w;
    int dh = new_shape - new_unpad_h;
    dw /= 2; //左边黑的距离
    dh /= 2; //上边喝的距离

    cv::resize(src, dst, cv::Size(new_unpad_w, new_unpad_h));
    cv::copyMakeBorder(dst, dst, dh, dh, dw, dw, cv::BORDER_CONSTANT, cv::Scalar(114, 114, 114));

    top = dh;
    left = dw;
    return dst;
}

