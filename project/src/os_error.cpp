#include "os_error.h"
namespace nano_edr {
// Перевод кода границы в вид отказа. Единственное место в программе, где
// os_status превращается во что-то плюсовое.
//
// OS_OK и OS_TIMEOUT — не отказы: вызывающий разбирает их до вызова. Если
// такой код всё же пришёл, ответ — kUnknown. OS_STOPPED от os_wait сюда тоже
// не доходит: Wait превращает его в WaitOutcome::kFinished. От остальных
// вызовов он означает нарушенный порядок — kBadCall.
OsErrorKind OsErrorKindOf(os_status status){
    switch (status) {
        case OS_NO_SUCH_PROCESS:
            return OsErrorKind::kNoSuchProcess;
        case OS_NO_SUCH_FILE:
            return OsErrorKind::kNoSuchFile;
        case OS_PID_REUSED:
            return OsErrorKind::kPidReused;
        case OS_ACCESS_DENIED:
            return OsErrorKind::kAccessDenied;
        case OS_BUSY:
            return OsErrorKind::kBusy;
        case OS_INVALID_ARG:
            return OsErrorKind::kInvalidArg;
        case OS_CONFIG_ERROR:
            return OsErrorKind::kConfigError;
        case OS_IO_ERROR:
            return OsErrorKind::kIoError;
        case OS_BUFFER_TOO_SMALL:
            return OsErrorKind::kIoError;
        case OS_UNSUPPORTED:
            return OsErrorKind::kUnsupported;
        case OS_STOPPED:
            return OsErrorKind::kBadCall;
        case OS_ALREADY_STARTED:
            return OsErrorKind::kBadCall;
        case OS_NOT_STARTED:
            return OsErrorKind::kBadCall;
        default:
            return OsErrorKind::kUnknown;
    }
}
// Собрать отказ: вид, строку границы и описание того, что делали.
OsError MakeOsError(os_status status, std::string context){
    OsError result;
    result.kind=OsErrorKindOf(status);
    result.text=os_status_str(status);
    result.context=std::move(context);
    return result;
}
// «os_file_delete(C:\a.js): OS_BUSY». Один формат на все места: три места
    // с тремя форматами читаются как три разные проблемы.
std::string OsError::Message() const{
    if (context.empty()) {
        return std::string(text);
    }
    return context+':'+' '+text;
}
// Текст исхода действия — для строки журнала: успех или причина отказа.
//
// Функция маленькая до неприличия, и существует она ровно затем, чтобы
// строка «OS_OK» не появилась ни в одном файле выше обёртки. Иначе критерий
// занятия («ни один статус os.h не виден выше обёртки») превращается
// в «почти ни один», а «почти» здесь и есть та щель, через которую граница
// расползается обратно.
//
// Возвращает указатель на статическую строку: у отказа это то же, что
// в OsError::text, у успеха — литерал.
const char* OutcomeText(const std::expected<void, OsError>& result){
    if (result){return "OS_OK";}
    return result.error().text;
}
}   // namespace nano_edr