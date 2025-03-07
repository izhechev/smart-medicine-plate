/**
 * This function is used to map form errors to a single key in the errors object.
 * This is useful when you have multiple errors that are related to the same field.
 * For example, if you have multiple errors related to the email field, you can map
 * them to a single key in the errors object called 'email'.
 */
export default function mapFormErrors(errors: any, keyword: string) {
    let keywordErrors = Object.keys(errors).filter((key) =>
        key.toLowerCase().includes(keyword)
    );
    if (keywordErrors.length > 0) {
        // combine all keyword errors into one array
        errors[keyword] = keywordErrors.flatMap((errorKey) => errors[errorKey]);
        // remove the original error keys
        keywordErrors.forEach((errorKey) => delete errors[errorKey]);
    }
    return errors;
}
