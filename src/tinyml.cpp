#include "tinyml.h"

// Globals, for the convenience of one-shot setup.
String text_res[] = {
    "Cold",
    "Normal",
    "turn on AC"
};

namespace
{
    tflite::ErrorReporter *error_reporter = nullptr;
    const tflite::Model *model = nullptr;
    tflite::MicroInterpreter *interpreter = nullptr;
    TfLiteTensor *input = nullptr;
    TfLiteTensor *output = nullptr;
    // constexpr int kTensorArenaSize = 8 * 1024; // Adjust size based on your model
    // constexpr int kTensorArenaSize = model_tflite_len; // Adjust size based on your model
    constexpr int kTensorArenaSize = climate_model_tflite_len; // Adjust size based on your model
    uint8_t tensor_arena[kTensorArenaSize];
} // namespace

float max(float a, float b)
{
    return (a > b) ? a : b;
}

void setupTinyML()
{
    Serial.println("TensorFlow Lite Init....");
    static tflite::MicroErrorReporter micro_error_reporter;
    error_reporter = &micro_error_reporter;

    // model = tflite::GetModel(dht_anomaly_model_tflite); // g_model_data is from model_data.h
    // model = tflite::GetModel(model_tflite); // g_model_data is from model_data.h
    model = tflite::GetModel(climate_model_tflite); // g_model_data is from model_data.h
    if (model->version() != TFLITE_SCHEMA_VERSION)
    {
        error_reporter->Report("Model provided is schema version %d, not equal to supported version %d.",
                               model->version(), TFLITE_SCHEMA_VERSION);
        return;
    }

    static tflite::AllOpsResolver resolver;
    static tflite::MicroInterpreter static_interpreter(
        model, resolver, tensor_arena, kTensorArenaSize, error_reporter);
    interpreter = &static_interpreter;

    TfLiteStatus allocate_status = interpreter->AllocateTensors();
    if (allocate_status != kTfLiteOk)
    {
        error_reporter->Report("AllocateTensors() failed");
        return;
    }

    input = interpreter->input(0);
    output = interpreter->output(0);

    Serial.println("TensorFlow Lite Micro initialized on ESP32.");
}

void tiny_ml_task(void *pvParameters)
{

    setupTinyML();

    while (1)
    {

        // Prepare input data (e.g., sensor readings)
        // For a simple example, let's assume a single float input
        sensorData copy;
        // input->data.f[0] = glob_temperature;
        // input->data.f[1] = glob_humidity;
        if (xQueueReceive(pressQueue, &copy, portMAX_DELAY)){

            // Serial.println("TinyML Task received data from queue");
            // xQueueSend(pressQueue, &copy, 0);
            xQueueSend(pressQueue, &copy, 0);
        }
        // preprocess data
        float temp = (copy.temperature - temp_mean) / temp_std;
        float humid = (copy.humidity - humidity_mean) / humidity_std;

        // float temp = (27.1 - temp_mean) / temp_std;
        // float humid = (93.5 - humidity_mean) / humidity_std;

        input->data.f[0] = temp;
        input->data.f[1] = humid;

        // Run inference
        TfLiteStatus invoke_status = interpreter->Invoke();
        if (invoke_status != kTfLiteOk)
        {
            error_reporter->Report("Invoke failed");
            return;
        }

        vTaskDelay(100); // Small delay to ensure stability
        // Get and process output
        // float result = max(output->data.f[0], max(output->data.f[1], output->data.f[2]));
        // int result_index = (output->data.f[0] > output->data.f[1]) ? ((output->data.f[0] > output->data.f[2]) ? 0 : 2) : ((output->data.f[1] > output->data.f[2]) ? 1 : 2);

        bool result = output->data.f[0] > 0.5 ? true : false;

        // Serial.println("Initial temp and humid:");
        // Serial.print(copy.temperature);
        // Serial.print(", ");
        // Serial.println(copy.humidity);
        // Serial.print("Preprocessed Input - Temp: ");
        // Serial.print(temp);
        // Serial.print(", Humidity: ");
        // Serial.println(humid);
        // Serial.println("Inference full: ");
        // Serial.print(output->data.f[0]);
        // Serial.print(", ");
        // Serial.print(output->data.f[1]);
        // Serial.print(", ");
        // Serial.println(output->data.f[2]);
        // Serial.print("Inference result: ");
        // Serial.println(result);
        // Serial.print("Action: ");
        // Serial.println(text_res[result_index]);
        // xQueueSend(lightModeCmd, &result_index, 0);
        xQueueSend(AI_Abnormal_Detect, &result, 0);
        vTaskDelay(2000);
    }
}